#include "parser.h"
#include "handler.h"
#include <math.h>
#include <stdlib.h>



void freeMWVObject(mwvObject* mwvObj) {
    if (!mwvObj) return;
    for (uint32_t i=0; i<mwvObj->notes; i++) {
        if ((mwvObj->array)[i].totalBends>0 && (mwvObj->array)[i].bends) free((mwvObj->array)[i].bends);
    }
    if (mwvObj->array) free(mwvObj->array);
    free(mwvObj);
}

int writeUI8(FILE* fptr, uint8_t w) {
    if (!fptr) return 1;
    putc(w&0xFF, fptr);
    return 0;
}

int writeUI16(FILE* fptr, uint16_t w) {
    if (!fptr) return 1;
    putc((w&0xFF), fptr);
    putc(((w>>8)&0xFF), fptr);
    return 0;
}

int writeUI32(FILE* fptr, uint32_t w) {
    if (!fptr) return 1;
    for (int i=0; i<4; i++) putc(((w>>(8*i))&0xFF), fptr);
    return 0;
}

int exportMWV(mwvObject* mwv, const char* filename) {
    if (!mwv) return 1;
    if (!(mwv->array)) return 1;
    if (!filename) return 1;

    FILE* fptr = fopen(filename, "wb");
    writeUI32(fptr, mwv->bitsPerSample);
    writeUI32(fptr, mwv->tempo);
    writeUI32(fptr, mwv->notes);
    writeUI32(fptr, mwv->stereo);

    for (uint32_t i=0; i<(mwv->notes); i++) {
        noteObject nt = (mwv->array)[i];
        writeUI8(fptr, nt.note);
        writeUI8(fptr, nt.mode);
        writeUI8(fptr, nt.volume);
        writeUI8(fptr, nt.envelope);
        writeUI8(fptr, nt.speakerOutput);
        writeUI8(fptr, nt.easeInOut);
        writeUI16(fptr, nt.duration);
        writeUI32(fptr, nt.timestamp);
        writeUI16(fptr, nt.totalBends);
        for (uint16_t j=0; j<nt.totalBends; j++) {
            writeUI16(fptr, nt.bends[j].bend);
            writeUI16(fptr, nt.bends[j].timestamp);
            if ((nt.bends[j].bend)==0) {
                fprintf(stderr, "WARNING: Irregular value for bend!\n");
            }
        }
    }

    fclose(fptr);
    return 0;
}


void _logPitch(uint16_t pitchEval) {
    printf("Semitone offset: %g | Actual value: %u\n", (pitchEval-32768.0)/128.0, pitchEval);
}

int updatePitchValue(ChannelState* cs) {
    if (!cs) return 1;

    cs->bendBandwidth = cs->bendBandwidthX + 0.01*(cs->bendBandwidthY);
    cs->pitchVal = ((float)(cs->pitchBend)-8192)*(cs->bendBandwidth/8192.0);
    cs->evalBend = round(128*cs->pitchVal+32768);
    //_logPitch(cs->evalBend);
    if (cs->evalBend == 0) {
        fprintf(stderr, "WTF?? Pitch is -256?\n");
    }
    return 0;
}


int resetController(MidiController* ctrl, uint16_t division) {
    if (!ctrl) return 1;

    ctrl->microsecondsPQN=500000;
    ctrl->timestamp=0;
    ctrl->tempo=120;
    ctrl->division=division;

    for (int i=0; i<16; i++) {
        ctrl->channels[i].program = 0;
        ctrl->channels[i].volume = 127;
        ctrl->channels[i].bendBandwidthX = 2;
        ctrl->channels[i].bendBandwidthY = 0;
        ctrl->channels[i].bendBandwidth = 2;
        ctrl->channels[i].pitchVal = 0;
        ctrl->channels[i].pitchBend = 8192;
        ctrl->channels[i].rpn_lsb = 127;
        ctrl->channels[i].rpn_msb = 127;
        ctrl->channels[i].evalBend = 32768;
        ctrl->channels[i].pan = 0;                 // Not implemented
    }
    return 0;
}



int mergeMidi(MidiData* md, MidiMessage* msgarr, uint32_t msgs, double rate, uint32_t* unknownMsgNum, MidiController* controller, LogsParams logsp) {
    TrackState* trackst = malloc(sizeof(TrackState)*(md->tracks));
    if (!trackst) {
        if (logsp.errors) fprintf(stderr, "`mergeMidi()`: `TrackState` malloc failed\n");
        free(msgarr);
        freeParsedMidi(md);
        return 1;
    }

    for (uint32_t i=0; i<(md->tracks); i++) {
        trackst[i].alive = ((md->trackChunks)[i].num)?1:0;
        trackst[i].idx = 0;
        trackst[i].origin = (md->trackChunks)[i].events;
        trackst[i].total = (md->trackChunks)[i].num;
        trackst[i].ticksLeft = ((md->trackChunks)[i].num)?((md->trackChunks)[i].events[0].vtime):0;
    }

    uint16_t division = md->division;
    resetController(controller, division);

    int32_t trackMinIdx=-1;
    uint32_t trackMinTicks=UINT32_MAX, trackNum=(md->tracks);
    *unknownMsgNum = 0;
    enum MidiMessagesConversion mes;
    TrackEvent ev;
    double dtime, rateInv = 1.0/rate;

    //printf("Executing `mergeMidi()` with `rate=%g`\n", rate);
    
    uint8_t ch;

    for (uint32_t i=0; i<msgs; i++) {
        trackMinIdx=-1; trackMinTicks=UINT32_MAX;

        for (uint32_t j=0; j<trackNum; j++) {
            if (trackst[j].alive) {
                if (trackMinIdx==-1 || trackMinTicks>trackst[j].ticksLeft) {
                    trackMinIdx = j;
                    trackMinTicks = trackst[j].ticksLeft;
                }
            }
        }

        if (trackMinIdx==-1) {
            // Everything is finished - Should have filled the whole array, but just in case:
            *unknownMsgNum += (msgs-i);
            for (; i<msgs; i++) {
                msgarr[i].time = 0;
                msgarr[i].message = MEC_IGNORE;
                msgarr[i].channel = -1;
                msgarr[i].val1 = 0;
                msgarr[i].val2 = 0;
                msgarr[i].val3 = 0;
            }
            break;
        }

        
        ev = (trackst[trackMinIdx].origin)[trackst[trackMinIdx].idx];
        mes = convertEventToMessage(ev);
        dtime = trackMinTicks*((double)(controller->microsecondsPQN))/(1000000.0*division);   // ev.vtime
        controller->timestamp += dtime;
        msgarr[i].time = rateInv*(controller->timestamp);
        msgarr[i].message = mes;

        if (mes==MEC_IGNORE) {
            msgarr[i].channel = -1;
            msgarr[i].val1 = 0;
            msgarr[i].val2 = 0;
            msgarr[i].val3 = 0;
            msgarr[i].message = MEC_IGNORE;
            (*unknownMsgNum)++;

        } else if (mes==MEC_TEMPO_SETTING) {
            if (ev.event.meta.bytes && ev.event.meta.length==3) {
                controller->microsecondsPQN = (ev.event.meta.bytes[0] << 16)|(ev.event.meta.bytes[1] << 8)|(ev.event.meta.bytes[2]);
                controller->tempo = 60000000.0/controller->microsecondsPQN;
            }
            msgarr[i].channel = -1;
            msgarr[i].val1 = 0;
            msgarr[i].val2 = 0;
            msgarr[i].val3 = 0;
            msgarr[i].message = MEC_IGNORE;
            (*unknownMsgNum)++;
            
        } else if (mes==MEC_CONTROL_CHANGE) {
            ch = ev.event.midi.channel;
            msgarr[i].channel = ch;
            if (ev.event.midi.val1==101) {  // Registered Parameter Number MSB
                controller->channels[ch].rpn_msb = ev.event.midi.val2;
                msgarr[i].message = MEC_IGNORE;
                (*unknownMsgNum)++;

            } else if (ev.event.midi.val1==100) {   // Registered Parameter Number LSB
                controller->channels[ch].rpn_lsb = ev.event.midi.val2;
                msgarr[i].message = MEC_IGNORE;
                (*unknownMsgNum)++;

            } else if (ev.event.midi.val1==6) {    // Data Entry MSB
                if (!(controller->channels[ch].rpn_msb) && !(controller->channels[ch].rpn_lsb)) {
                    controller->channels[ch].bendBandwidthX = ev.event.midi.val2;
                    updatePitchValue(&(controller->channels[ch]));
                    msgarr[i].message = MEC_EVALUATED_PITCH;
                    msgarr[i].val1 = (uint8_t)(0xFF&(controller->channels[ch].evalBend));
                    msgarr[i].val2 = (uint8_t)(0xFF&(controller->channels[ch].evalBend >> 8));

                } else {
                    msgarr[i].message = MEC_IGNORE;
                    (*unknownMsgNum)++;
                }

            } else if (ev.event.midi.val1==38) {    // Data Entry LSB
                if (!(controller->channels[ch].rpn_msb) && !(controller->channels[ch].rpn_lsb)) {
                    controller->channels[ch].bendBandwidthY = ev.event.midi.val2;
                    updatePitchValue(&(controller->channels[ch]));
                    msgarr[i].message = MEC_EVALUATED_PITCH;
                    msgarr[i].val1 = (uint8_t)(0xFF&(controller->channels[ch].evalBend));
                    msgarr[i].val2 = (uint8_t)(0xFF&(controller->channels[ch].evalBend >> 8));

                } else {
                    msgarr[i].message = MEC_IGNORE;
                    (*unknownMsgNum)++;
                }
            } else {
                if (ev.event.midi.val1 == 99 || ev.event.midi.val1 == 98) {
                    controller->channels[ch].rpn_msb = 127;
                    controller->channels[ch].rpn_lsb = 127;
                }
                msgarr[i].message = MEC_IGNORE;
                (*unknownMsgNum)++;
            }
        } else if (mes==MEC_PITCH_WHEEL_CHANGE) {
            ch = ev.event.midi.channel;
            msgarr[i].channel = ev.event.midi.channel;
            controller->channels[ch].pitchBend = (ev.event.midi.val2<<7)|ev.event.midi.val1;
            updatePitchValue(&(controller->channels[ch]));
            msgarr[i].message = MEC_EVALUATED_PITCH;
            msgarr[i].val1 = (uint8_t)(0xFF&(controller->channels[ch].evalBend));
            msgarr[i].val2 = (uint8_t)(0xFF&(controller->channels[ch].evalBend >> 8));

        } else {
            msgarr[i].channel = ev.event.midi.channel;
            msgarr[i].val1 = ev.event.midi.val1;
            msgarr[i].val2 = ev.event.midi.val2;
            msgarr[i].val3 = 0;
        }
        

        for (uint32_t j=0; j<trackNum; j++) {
            if (trackst[j].alive) {
                if ((int32_t)j==trackMinIdx) {
                    if ((++(trackst[j].idx))<trackst[j].total) {
                        trackst[j].ticksLeft = (trackst[j].origin)[trackst[j].idx].vtime;
                        trackst[j].alive = 1;
                    } else {
                        trackst[j].ticksLeft = 0;
                        trackst[j].alive = 0;
                    }
                    
                } else {
                    trackst[j].ticksLeft -= trackMinTicks;
                }
            }
        }
    }

    
    free(trackst);
    return 0;
}

int makeCompact(MidiMessage* msgarr, uint32_t msgs, MidiMessage* msgArrCompact) {
    uint32_t arrIdx=0, notes=0;
    for (uint32_t i=0; i<msgs; i++) {
        if (msgarr[i].message != MEC_IGNORE) {
            msgArrCompact[arrIdx++] = msgarr[i];
            notes += (msgarr[i].message==MEC_NOTE_ON && msgarr[i].val2>0);
        }
    }
    return notes;
}



int handleNoteOn(MidiMessage* msgArrCompact, uint32_t msgs, uint32_t i, MidiController* controller, noteObject* noteArr, uint32_t notes, uint32_t arrIdx, InstrumentStats* stats, uint32_t quality) {
    if (arrIdx>=notes || !msgArrCompact || !controller || !noteArr) return 1; 
    
    // Initializing the variables
    uint8_t curNote=msgArrCompact[i].val1, curChannel=msgArrCompact[i].channel;
    uint32_t endIdx=i+1, bends;
    uint16_t curBend=(controller->channels)[curChannel].evalBend, lastBendVal, tempBend;
    uint32_t lastBendTimestamp=(uint32_t)(msgArrCompact[i].time*quality);
    uint32_t noteTimestamp = lastBendTimestamp;
    lastBendVal = curBend;
    bends=(lastBendVal!=32768);
    
    // Counting the bended notes
    //!(endIdx>=msgs || (msgArrCompact[endIdx].channel==curChannel && msgArrCompact[endIdx].val1==curNote && (msgArrCompact[endIdx].message==MEC_NOTE_OFF || (msgArrCompact[endIdx].message==MEC_NOTE_ON && msgArrCompact[endIdx].val2)))))
    //while (endIdx<msgs && (msgArrCompact[endIdx].channel!=curChannel || msgArrCompact[endIdx].val1!=curNote || (msgArrCompact[endIdx].message!=MEC_NOTE_OFF && (msgArrCompact[endIdx].message!=MEC_NOTE_ON || msgArrCompact[endIdx].val2)))) {
    while (endIdx<msgs && (msgArrCompact[endIdx].channel!=curChannel || msgArrCompact[endIdx].val1!=curNote || (msgArrCompact[endIdx].message!=MEC_NOTE_OFF && msgArrCompact[endIdx].message!=MEC_NOTE_ON))) {
        if (msgArrCompact[endIdx].message==MEC_EVALUATED_PITCH && msgArrCompact[endIdx].channel==curChannel) {
            tempBend = ((uint16_t)msgArrCompact[endIdx].val1)|(((uint16_t)msgArrCompact[endIdx].val2)<<8);
            if (lastBendVal!=tempBend && (lastBendTimestamp!=(uint32_t)(msgArrCompact[endIdx].time*quality) || lastBendTimestamp==noteTimestamp)) {
                lastBendTimestamp = (uint32_t)(msgArrCompact[endIdx].time*quality);
                lastBendVal = tempBend;
                bends++;
            } else if (lastBendVal!=tempBend && lastBendTimestamp==(uint32_t)(msgArrCompact[endIdx].time*quality)) {
                lastBendVal = tempBend;
            }
        }
        endIdx++;
    }
    
    if (endIdx>=msgs) endIdx=msgs-1;

    NoteConversion convNote = convertNote(curChannel, (controller->channels)[curChannel].program, curNote, msgArrCompact[i].val2);

    noteArr[arrIdx].note = convNote.note;
    noteArr[arrIdx].mode = convNote.mode;
    noteArr[arrIdx].volume = convNote.volume;

    noteArr[arrIdx].envelope = 0;
    noteArr[arrIdx].speakerOutput = 0;
    noteArr[arrIdx].easeInOut = 0x12;
    noteArr[arrIdx].timestamp = noteTimestamp;
    noteArr[arrIdx].duration = (uint16_t)((msgArrCompact[endIdx].time-msgArrCompact[i].time)*quality);

    if (noteArr[arrIdx].duration/quality>120) {
        fprintf(stderr, "WARNING: Note #%d has a huge duration\n", arrIdx);
    }
    if (noteArr[arrIdx].timestamp/quality>600) {
        fprintf(stderr, "WARNING: Note #%d has a huge timestamp\n", arrIdx);
    }

    noteArr[arrIdx].bends = NULL;
    noteArr[arrIdx].totalBends = bends;

    // Applying the bended notes
    if (bends) {
        lastBendTimestamp=(uint32_t)(msgArrCompact[i].time*quality);
        lastBendVal = curBend;
        noteArr[arrIdx].bends = malloc(sizeof(bendStruct)*bends);
        if (noteArr[arrIdx].bends) {
            uint16_t bendi=0;
            if (curBend!=32768) {
                noteArr[arrIdx].bends[0].bend = curBend;
                noteArr[arrIdx].bends[0].timestamp = 0;
                bendi++;
            }
            
            for (uint32_t it=i+1; it<=endIdx; it++) {
                if (msgArrCompact[it].message==MEC_EVALUATED_PITCH && msgArrCompact[it].channel==curChannel) {
                    tempBend = ((uint16_t)msgArrCompact[it].val1)|(((uint16_t)msgArrCompact[it].val2)<<8);
                    if (lastBendVal!=tempBend) {
                        if (lastBendTimestamp==(uint32_t)(msgArrCompact[it].time*quality) && lastBendTimestamp>noteTimestamp) {
                            noteArr[arrIdx].bends[bendi-1].bend = (lastBendVal=tempBend);
                            noteArr[arrIdx].bends[bendi-1].timestamp = (uint16_t)((msgArrCompact[it].time-msgArrCompact[i].time)*quality);
                            
                        } else {
                            if (bendi>=bends) {
                                fprintf(stderr, "There's an issue calculating the pitch bends number\n");
                                break;
                            }
                            noteArr[arrIdx].bends[bendi].bend = (lastBendVal=tempBend);
                            noteArr[arrIdx].bends[bendi].timestamp = (uint16_t)((msgArrCompact[it].time-msgArrCompact[i].time)*quality);
                            lastBendTimestamp = (uint32_t)(msgArrCompact[it].time*quality);
                            bendi++;
                        }
                    }
                }
            }
            if (bendi<bends) {
                fprintf(stderr, "Found less bend events than expected\n");
            }

        } else {
            noteArr[arrIdx].totalBends = 0;
        }
    }
    return updateInstrumentStats(stats, curChannel, (controller->channels)[curChannel].program);
}

int resetInstrumentStats(InstrumentStats* arr) {
    for (int i=0; i<129; i++) {
        arr[i].instrument = 255;
        arr[i].mwv = 0;
        arr[i].notes = 0;
    }
    return 0;
}

int convertToMWV(MidiData* md, const char* filename, uint32_t quality, double rate, LogsParams logsp) {
    if (!md) return 1;

    uint32_t msgs = 0;
    for (uint32_t i=0; i<(md->tracks); i++) msgs += (md->trackChunks[i].num);

    if (!msgs) return 1;

    MidiMessage* msgarr = malloc(sizeof(MidiMessage)*msgs);
    if (!msgarr) {
        if (logsp.errors) fprintf(stderr, "`convertToMWV()`: `MidiMessage` malloc failed\n");
        freeParsedMidi(md);
        return 1;
    }

    uint32_t unknownMsgNum=0;

    uint16_t division = md->division;
    MidiController controller;
    resetController(&controller, division);
    

    mergeMidi(md, msgarr, msgs, rate, &unknownMsgNum, &controller, logsp);
    freeParsedMidi(md);
    

    MidiMessage* msgArrCompact = malloc(sizeof(MidiMessage)*(msgs-unknownMsgNum));
    if (!msgArrCompact) {
        if (logsp.errors) fprintf(stderr, "`convertToMWV()`: `MidiMessage` 2nd malloc failed\n");
        free(msgarr);
        return 1;
    }

    uint32_t notes = makeCompact(msgarr, msgs, msgArrCompact);
    if (!notes) {
        if (logsp.errors) fprintf(stderr, "`convertToMWV()`: No notes found\n");
        free(msgArrCompact);
        return 1;
    }

    msgs-=unknownMsgNum;
    free(msgarr);

    noteObject* noteArr = malloc(sizeof(noteObject)*notes);
    if (!noteArr) {
        if (logsp.errors) fprintf(stderr, "`convertToMWV()`: `noteArr` malloc failed\n");
        free(msgArrCompact);
        return 1;
    }

    resetController(&controller, division);
    uint32_t arrIdx=0;
    InstrumentStats stats[129];
    resetInstrumentStats(stats);

    for (uint32_t i=0; i<msgs; i++) {
        switch (msgArrCompact[i].message) {
            case MEC_NOTE_ON: {
                if (!(msgArrCompact[i].val2)) break;
                if (arrIdx>=notes) {
                    fprintf(stderr, "`convertToMWV()`: There's an issue calculating the number of notes\n");
                    break;
                }
                
                handleNoteOn(msgArrCompact, msgs, i, &controller, noteArr, notes, arrIdx++, stats, quality);
                break;
            }

            case MEC_PROGRAM_CHANGE: {
                controller.channels[msgArrCompact[i].channel].program = msgArrCompact[i].val1;
                break;
            }

            case MEC_EVALUATED_PITCH: {
                controller.channels[msgArrCompact[i].channel].evalBend = ((uint16_t)msgArrCompact[i].val1)|(((uint16_t)msgArrCompact[i].val2)<<8);
                break;
            }

            case MEC_NOTE_OFF:
            case MEC_TEMPO_SETTING:
            case MEC_IGNORE:
            default:
                break;
        }
    }

    free(msgArrCompact);

    printInstrumentStats(stats);

    mwvObject* obj = malloc(sizeof(mwvObject));
    obj->bitsPerSample = 16;
    obj->tempo = 60*quality;
    obj->stereo = 0;
    obj->notes = notes;
    obj->array = noteArr;

    exportMWV(obj, filename);
    freeMWVObject(obj);
    
    return 0;
}