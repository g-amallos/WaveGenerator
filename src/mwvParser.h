#ifndef H_MWV_PARSER
#define H_MWV_PARSER
#include <stdio.h>
#include <stdint.h>


typedef struct {
    uint16_t bend;
    uint16_t timestamp;
} bendStruct;

typedef struct {    // Takes 12 bytes instead of 10 due to padding. So I can add 2 more bytes per note.
    uint8_t note;
    uint8_t mode;
    uint8_t volume;
    uint8_t envelope;
    uint8_t speakerOutput;      // If mode is stereo, which speaker will it be played on? (0 left, 1 right, 2 both)
    uint8_t easeInOut;
    uint16_t duration;
    uint32_t timestamp;
    double phase;
    uint16_t totalBends;
    bendStruct* bends;
} noteObject;

typedef struct mwvObject {
    uint32_t bitsPerSample;
    uint32_t tempo;
    uint32_t notes;
    uint32_t stereo;
    noteObject* array;
} mwvObject;

typedef struct {
    uint64_t maxVolume;
    uint64_t maxTimestamp;
    double dblMaxVol;
    double duration;
} mwvParseAnalytics;


void freeMWVObject(mwvObject* mwvObj);
mwvObject* parseMWVfromFile(FILE* fptr);
mwvParseAnalytics findMaxVolume(mwvObject* mwv);
//void logMWVdata(mwvObject* mwv);
void secondPassForDurationConstraints(mwvObject* mwv);

#endif