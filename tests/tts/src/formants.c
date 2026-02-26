#include "formants.h"
#include <math.h>


Phoneme Phonemes[PS_Q+1] = {
    [PS_A] = {
        .id = PS_A,
        .sound = "/a/",
        .type = PT_VOWEL,
        .freqs = {730, 1090, 2440, 3400},
        .bands = {80, 90, 120, 130},
        .amps = {0.5, 0.25, 0.05, 0.01}
    },
    [PS_E] = {
        .id = PS_E,
        .sound = "/e/",
        .type = PT_VOWEL,
        .freqs = {500, 1800, 2500, 3500},
        .bands = {80, 100, 120, 150},
        .amps = {0.4, 0.15, 0.05, 0.01}
    },
    [PS_I] = {
        .id = PS_I,
        .sound = "/i/",
        .type = PT_VOWEL,
        .freqs = {280, 2250, 2800, 3450},
        .bands = {60, 90, 120, 150},
        .amps = {0.4, 0.2, 0.05, 0.01}
    },
    [PS_O] = {
        .id = PS_O,
        .sound = "/o/",
        .type = PT_VOWEL,
        .freqs = {365, 941, 2900, 3500},
        .bands = {100, 100, 170, 600},
        .amps = {0.5000, 0.2233, 0.0100, 0.0050}
    },
    [PS_U] = {
        .id = PS_U,
        .sound = "/u/",
        .type = PT_VOWEL,
        .freqs = {330, 870, 2250, 3000},
        .bands = {60, 80, 100, 200},
        .amps = {0.5, 0.17, 0.01, 0.003}
    },
    [PS_UX] = {
        .id = PS_UX,
        .sound = "/ui/",
        .type = PT_VOWEL,
        .freqs = {316, 1963, 2456, 3447},
        .bands = {150, 120, 130, 500},
        .amps = {0.3939, 0.0989, 0.0500, 0.0089}
    },
    [PS_AE] = {
        .id = PS_AE,
        .sound = "/ae/",
        .type = PT_VOWEL,
        .freqs = {330, 900, 1850, 3000},
        .bands = {85, 120, 150, 600},
        .amps = {0.4456, 0.2812, 0.0199, 0.0089}
    },
    [PS_OE] = {
        .id = PS_OE,
        .sound = "/oe/",
        .type = PT_VOWEL,
        .freqs = {390, 1679, 2295, 3342},
        .bands = {80, 120, 160, 500},
        .amps = {0.3972, 0.1581, 0.0500, 0.0089}
    },
    [PS_L] = {  // GOOD ENOUGH
        .id = PS_L,
        .sound = "/l/",
        .type = PT_APPROXIMANT,
        .freqs = {350, 1050, 2800, 3800},
        .bands = {60, 100, 150, 400},
        .amps = {0.1839, 0.05, 0.0281, 0.0089}
    },
    [PS_UH] = { // NOT GOOD
        .id = PS_UH,
        .sound = "/uh/",
        .type = PT_APPROXIMANT,
        .freqs = {440, 1020, 2240, 3500},
        .bands = {160, 280, 320, 400},
        .amps = {0.1856, 0.0556, 0.0100, 0.0050}
    },
    [PS_Y] = {  // MEH
        .id = PS_Y,
        .sound = "/y/",
        .type = PT_APPROXIMANT,
        .freqs = {215, 2362, 3498, 3721},
        .bands = {60, 140, 300, 350},
        .amps = {0.3539, 0.0500, 0.02, 0.008}
    },
    [PS_M] = {
        .id = PS_M,
        .sound = "/m/",
        .type = PT_NASAL,
        .freqs = {200, 1000, 2500, 3500},
        .bands = {50, 100, 150, 500},
        .amps = {0.4456, 0.0281, 0.0089, 0.0028}
    },
    [PS_N] = {
        .id = PS_N,
        .sound = "/n/",
        .type = PT_NASAL,
        /*
        .freqs = {280, 1264, 2689, 3830},
        .bands = {50, 120, 160, 500},
        */
        .freqs = {230, 1480, 2535, 3805},
        .bands = {80, 120, 180, 300},
        .amps = {0.3, 0.04, 0.017, 0.0025}
    },
    [PS_NG] = {
        .id = PS_NG,
        .sound = "/ng/",
        .type = PT_NASAL,
        .freqs = {280, 2300, 2750, 3500},
        .bands = {70, 120, 150, 200},
        .amps = {0.4, 0.04, 0.04, 0.005}
    },
    [PS_R] = {
        .id = PS_R,
        .sound = "/r/",
        .type = PT_APPROXIMANT,
        .freqs = {440, 1518, 2588, 3400},
        .bands = {120, 150, 180, 600},
        .amps = {0.2272, 0.0581, 0.0289, 0.003}
    },
    [PS_H] = {
        .id = PS_H,
        .sound = "/h/",
        .type = PT_FRICATIVE,
        .freqs = {1500, 2000, 2500, 3500},
        .bands = {500, 500, 500, 500},
        .amps = {0.1581, 0.1581, 0.0889, 0.0500}
    },
    [PS_S] = {
        .id = PS_S,
        .sound = "/s/",
        .type = PT_FRICATIVE,
        .freqs = {4000, 5000, 6000, 7000},
        .bands = {400, 500, 600, 800},
        .amps = {0.5000, 0.2812, 0.1581, 0.0889}
    },
    [PS_G] = {
        .id = PS_G,
        .sound = "/g/",
        .type = PT_PLOSIVE,
        .freqs = {200, 2100, 2600, 3200},
        .bands = {60, 120, 150, 200},
        .amps = {0.4, 0.05, 0.05, 0.01}
    },
    [PS_K] = {
        .id = PS_K,
        .sound = "/k/",
        .type = PT_PLOSIVE,
        .freqs = {200, 2300, 2500, 3500},
        .bands = {100, 200, 300, 400},
        .amps = {0.5000, 0.1581, 0.0889, 0.0281}
    },
    [PS_P] = {
        .id = PS_P,
        .sound = "/p/",
        .type = PT_PLOSIVE,
        .freqs = {200, 800, 2000, 3500},
        .bands = {100, 200, 300, 400},
        .amps = {0.5000, 0.1581, 0.0500, 0.0158}
    },
    [PS_T] = {
        .id = PS_T,
        .sound = "/t/",
        .type = PT_PLOSIVE,
        .freqs = {200, 1800, 2800, 3500},
        .bands = {100, 200, 300, 400},
        .amps = {0.5000, 0.1581, 0.0500, 0.0158}
    },
    [PS_D] = {
        .id = PS_D,
        .sound = "/d/",
        .type = PT_PLOSIVE,
        .freqs = {200, 1800, 2800, 3500},
        .bands = {100, 100, 150, 200},
        .amps = {0.5000, 0.0889, 0.0281, 0.0089}
    },
    [PS_Q] = {
        .id = PS_Q,
        .sound = "/q/",
        .type = PT_NONE,
        .freqs = {0, 0, 0, 0},
        .bands = {1, 1, 1, 1},
        .amps = {0.0, 0.0, 0.0, 0.0}
    },
};



PhonemeTypeSignature PhonemeTypeSignatures[PT_NONE+1] = {
    [PT_VOWEL] = {
        .type = PT_VOWEL,
        .durations = {
            [PT_VOWEL] = 0.2,
            [PT_APPROXIMANT] = 0.25,
            [PT_NASAL] = 0.23,
            [PT_FRICATIVE] = 0.22,
            [PT_PLOSIVE] = 0.3,
            [PT_NONE] = 0.2
        },
        .interpolations = {
            [PT_VOWEL] = 0.3,
            [PT_APPROXIMANT] = 0.15,
            [PT_NASAL] = 0.08,
            [PT_FRICATIVE] = 0.1,
            [PT_PLOSIVE] = 0.1,
            [PT_NONE] = 0.16
        }
    },

    [PT_APPROXIMANT] = {
        .type = PT_APPROXIMANT,
        .durations = {
            [PT_VOWEL] = 0.2,
            [PT_APPROXIMANT] = 0.2,
            [PT_NASAL] = 0.18,
            [PT_FRICATIVE] = 0.2,
            [PT_PLOSIVE] = 0.18,
            [PT_NONE] = 0.23
        },
        .interpolations = {
            [PT_VOWEL] = 0.25,
            [PT_APPROXIMANT] = 0.25,
            [PT_NASAL] = 0.2,
            [PT_FRICATIVE] = 0.1,
            [PT_PLOSIVE] = 0.1,
            [PT_NONE] = 0.16
        }
    },

    [PT_NASAL] = {
        .type = PT_NASAL,
        .durations = {
            [PT_VOWEL] = 0.12,
            [PT_APPROXIMANT] = 0.18,
            [PT_NASAL] = 0.18,
            [PT_FRICATIVE] = 0.2,
            [PT_PLOSIVE] = 0.15,
            [PT_NONE] = 0.2
        },
        .interpolations = {
            [PT_VOWEL] = 0.3,
            [PT_APPROXIMANT] = 0.25,
            [PT_NASAL] = 0.23,
            [PT_FRICATIVE] = 0.12,
            [PT_PLOSIVE] = 0.1,
            [PT_NONE] = 0.16
        }
    },

    [PT_FRICATIVE] = {
        .type = PT_FRICATIVE,
        .durations = {
            [PT_VOWEL] = 0.22,
            [PT_APPROXIMANT] = 0.2,
            [PT_NASAL] = 0.2,
            [PT_FRICATIVE] = 0.12,
            [PT_PLOSIVE] = 0.16,
            [PT_NONE] = 0.2
        },
        .interpolations = {
            [PT_VOWEL] = 0.2,
            [PT_APPROXIMANT] = 0.2,
            [PT_NASAL] = 0.15,
            [PT_FRICATIVE] = 0.2,
            [PT_PLOSIVE] = 0.2,
            [PT_NONE] = 0.16
        }
    },

    [PT_PLOSIVE] = {
        .type = PT_PLOSIVE,
        .durations = {
            [PT_VOWEL] = 0.15,
            [PT_APPROXIMANT] = 0.15,
            [PT_NASAL] = 0.18,
            [PT_FRICATIVE] = 0.12,
            [PT_PLOSIVE] = 0.15,
            [PT_NONE] = 0.17
        },
        .interpolations = {
            [PT_VOWEL] = 0.5,
            [PT_APPROXIMANT] = 0.4,
            [PT_NASAL] = 0.2,
            [PT_FRICATIVE] = 0.2,
            [PT_PLOSIVE] = 0.2,
            [PT_NONE] = 0.2
        }
    },

    [PT_NONE] = {
        .type = PT_NONE,
        .durations = {
            [PT_VOWEL] = 0.22,
            [PT_APPROXIMANT] = 0.2,
            [PT_NASAL] = 0.2,
            [PT_FRICATIVE] = 0.2,
            [PT_PLOSIVE] = 0.2,
            [PT_NONE] = 0.15
        },
        .interpolations = {
            [PT_VOWEL] = 0,
            [PT_APPROXIMANT] = 0,
            [PT_NASAL] = 0,
            [PT_FRICATIVE] = 0,
            [PT_PLOSIVE] = 0,
            [PT_NONE] = 0
        }
    }

};


double randVal() {
    return ((double)rand() / RAND_MAX) * 2.0 - 1.0;
}

int isVowelLike(enum PhonemeTypes pht) {
    return (pht==PT_VOWEL || pht==PT_NASAL || pht==PT_APPROXIMANT);
}

void copyPhonemeTo(LivePhoneme* lvph, enum PhonemeSymbol src) {
    if (!lvph) return;
    for (int i=0; i<4; i++) {
        (lvph->freqs)[i] = Phonemes[src].freqs[i];
        (lvph->bands)[i] = Phonemes[src].bands[i];
        (lvph->amps)[i] = Phonemes[src].amps[i];
        (lvph->phases)[i] = 0;
    }
}

double lerp(double a, double b, double t) {
    if (t<=0) return a;
    if (t>=1) return b;
    return a+(b-a)*t;
}

void lerpPhonemeTo(LivePhoneme* lvph, enum PhonemeSymbol src1, enum PhonemeSymbol src2, double t) {
    if (!lvph) return;
    for (int i=0; i<4; i++) {
        (lvph->freqs)[i] = lerp(Phonemes[src1].freqs[i], Phonemes[src2].freqs[i], t);
        (lvph->bands)[i] = lerp(Phonemes[src1].bands[i], Phonemes[src2].bands[i], t);
        (lvph->amps)[i] = lerp(Phonemes[src1].amps[i], Phonemes[src2].amps[i], t);
    }
}


void updatePhase(double* phase, double bfreq, double inverseSampleRate) {
	*phase += M_TAU*bfreq*inverseSampleRate;
}


double oldUpdatePhoneme(LivePhoneme* lph, double f0, double inverseSampleRate) {
    if (!lph) return 0;
    double ret = 0;
    for (int i=0; i<4; i++) {
        if ((lph->amps)[i]>0 && (lph->freqs)[i]>0) {
            ret += (lph->amps)[i]*sin((lph->phases)[i]*(lph->freqs)[i]);
        }
    }
    updatePhase((lph->phases), f0, inverseSampleRate);
    return ret;
}



double updatePhoneme(LivePhoneme* lph, double f0, double current_time, double inverseSampleRate) {
    if (!lph || inverseSampleRate<0 || current_time<0) return 0;

    double final_sample = 0;
    double calc = lph->phases[0];
    double top = 5000.0/f0;

    for (double res = 1; res<top; res++) {
        double harmonic_amp = 0;
        for (int i = 0; i < 4; i++) {
            double dist = res*f0 - (lph->freqs)[i];
            double half_bw = lph->bands[i] / 2.0;
            double resonance = 1.0 / (1.0 + (dist * dist) / (half_bw * half_bw));
            harmonic_amp += resonance * lph->amps[i];
        }
        harmonic_amp *= (3.0/(3+res)); 
        final_sample += harmonic_amp * sin(calc*res);
    }

    updatePhase(lph->phases, f0, inverseSampleRate);
    return final_sample;
}



double getSampleForPhoneme(InterpolationPhoneme* iph, double f0, double dt, double inverseSampleRate, double phonemeDuration) {
    if (!iph) return 0;

    double inter = iph->interpolation;
    double perc = dt/phonemeDuration;

    enum PhonemeTypes type1=Phonemes[(iph->src1)].type, type2=Phonemes[(iph->src2)].type;
    double amps1[4], amps2[4], freqs1[4], freqs2[4], bands1[4], bands2[4];
    double amps[4], freqs[4], bands[4];

    if (iph->src1 == PS_Q && iph->interpolation < 1) return 0;

    int isVowel1 = isVowelLike(type1), isVowel2 = isVowelLike(type2);
    
    for (int i=0; i<4; i++) {
        if (isVowel1 || type1==PT_PLOSIVE) {
            amps1[i] = Phonemes[(iph->src1)].amps[i];
            freqs1[i] = Phonemes[(iph->src1)].freqs[i];
            bands1[i] = Phonemes[(iph->src1)].bands[i];
        } else {
            amps1[i] = 0;
            freqs1[i] = 0;
            bands1[i] = 1;
        }
        if (isVowel2) {
            amps2[i] = Phonemes[(iph->src2)].amps[i];
            bands2[i] = Phonemes[(iph->src2)].bands[i];
            freqs2[i] = Phonemes[(iph->src2)].freqs[i];
        } else {    // Maybe adjust later for certain phoneme types
            amps2[i] = 0;
            freqs2[i] = freqs1[i];
            bands2[i] = bands1[i];
        }

        if (!isVowel1) {
            freqs1[i] = freqs2[i];
            bands1[i] = bands2[i];
        }

        amps[i] = lerp(amps1[i], amps2[i], inter);
        bands[i] = lerp(bands1[i], bands2[i], inter);
        freqs[i] = lerp(freqs1[i], freqs2[i], inter);
    }

    double finalSample = 0;
    double calc = (iph->phase);
    int top = 5000.0/f0;

    double nasCoeff = lerp(type1==PT_NASAL, type2==PT_NASAL, inter);

    for (int res=0; res<top; res++) {
        double harmonic_amp = 0;
        for (int i=0; i<4; i++) {
            double dist = res*f0 - freqs[i];
            double half_bw = bands[i]*0.5;
            double resonance = 1.0/(1.0+(dist*dist)/(half_bw*half_bw));
            harmonic_amp += resonance*amps[i];
        }

        //harmonic_amp *= (3.0/(3+res)); 
        //harmonic_amp *= ((3.0-2*nasCoeff)/(3-2*nasCoeff+pow(res, 1+nasCoeff)));
        harmonic_amp *= ((3.0-2*nasCoeff)/(3-2*nasCoeff+res));
        finalSample += harmonic_amp*sin(calc*res);
    }
    
    if (type1==PT_VOWEL && type2==PT_PLOSIVE) {
        finalSample*=(1-inter);
    }


    if ((iph->src1)==PS_R || (iph->src2)==PS_R) {
        double rinterp = lerp((iph->src1)==PS_R, (iph->src2)==PS_R, inter);
        finalSample *= (0.6+0.4*(1-rinterp)+rinterp*0.4*sin(M_TAU*28.0*dt));
    }

    static double lastNoise = 0;
    

    if (iph->src1 == PS_T) {    // Test that doesn't work
        double noise = randVal();
        static double lastN = 0;
        double highPassNoise = noise - lastN;
        lastN = noise;
        finalSample += highPassNoise * 0.4 * exp2(-20*dt)*(1-perc);
    }

    if (iph->src1 == PS_D) {    // Maybe???
        finalSample += 0.2 * sin(iph->phase); 
    }
    
    if (type1 == PT_FRICATIVE || type2 == PT_FRICATIVE) {   // DOESN'T WORK (/s/h/)
        double amp1=lerp((type1==PT_FRICATIVE), (type2==PT_FRICATIVE), inter);
        double breathNoise = randVal();
        finalSample*=(1-amp1);
        
        if (iph->src1 == PS_H) {
            double noiseSample = 0;
            for (double freq_bin = 100; freq_bin < 8000; freq_bin += 50) {
                double bin_amp = 0;
                for (int i = 0; i < 4; i++) {
                    double dist = freq_bin - Phonemes[iph->src1].freqs[i];
                    double half_bw = Phonemes[iph->src1].bands[i] * 0.5;
                    double resonance = 1.0 / (1.0 + (dist * dist) / (half_bw * half_bw));
                    bin_amp += resonance * Phonemes[iph->src1].amps[i];
                }
                noiseSample += bin_amp;
            }
            finalSample += noiseSample*0.003*amp1*breathNoise;

        } else if (iph->src1 == PS_S) {
            
            double white = randVal();
            double hpNoise = white - lastNoise; 
            lastNoise = white;
            finalSample += (dt>0.5?1:(1-exp(-23*dt)))*0.025*amp1*(hpNoise + 0.1*sin(dt*1039)+0.08*sin(dt*49222));
        }
    }

    updatePhase(&(iph->phase), f0, inverseSampleRate);

    if (type1 == PT_PLOSIVE) {  // SOUNDS LIKE A DRUM  -  TRYING DIFFERENT APPROACHES (/g/d/k/t/)
        
        /*
        //double nperc = (1-perc)*(1-perc);
        double burstNoise = ((double)rand() / RAND_MAX) * 2.0 - 1.0;
        finalSample += burstNoise * 0.02 *exp2(-22.0*perc)* sin(M_TAU * f0 * dt);
        //finalSample += exp2(-20.0*perc)*0.1*sin(M_TAU*(f0*exp2(-3*perc))*dt);
        */

        /*
        double burstEnv = exp2(-20.0 * perc); 
        static double lastNoise = 0;    // Add it to the struct input.
        double rawNoise = ((double)rand() / RAND_MAX) * 2.0 - 1.0;
        double lowNoise = (0.9 * lastNoise) + (0.1 * rawNoise);
        lastNoise = lowNoise;
        finalSample = finalSample*(0.5+inter*0.5) + (1-inter)*lowNoise*0.2*burstEnv;
        */

        /*
        // better
        static double lastNoise = 0;
        double ampt = 1;//0.5*exp2(2*perc);
        double brsts = 0.1+0.9*pow(cos(M_TAU*200*dt), 12);
        double noiseAmp = 0*0.1*exp2(-20.0*perc);
        

        double noise = ((double)rand()/RAND_MAX)*2.0-1.0;
        lastNoise = (0.9 * lastNoise) + (0.1 * noise);
        double burstEnv = exp2(-20.0*perc)*brsts*lastNoise;
        finalSample = ampt*finalSample + noiseAmp*lastNoise+0.1*burstEnv;
        */

        /*
        double brsts = 0.1+0.9*pow(cos(M_TAU*200*dt), 12);
        static double lastNoise = 0;
        double noise = ((double)rand()/RAND_MAX)*2.0-1.0;
        lastNoise = (0.9 * lastNoise) + (0.1 * noise);
        double burstEnv = sin(M_TAU*1300*dt);
        double burstEnv = exp2(-20.0*perc)*brsts*lastNoise*sin(M_TAU*1300*dt);
        finalSample = finalSample*(0.5+perc*0.5) + (1-perc)*burstEnv*0.3;
        */

        double burstScale = 0;
        double noiseContribution = 0;
        if (perc < 0.3) {
            return 0;
        }
        else if (perc < 0.45) {
            double burstPerc = (perc - 0.3) / 0.15; 
            burstScale = exp(-10.0 * burstPerc);
            double noise = randVal();
            noiseContribution = noise * burstScale * 0.2;
            return noiseContribution;
        }
        double transitionPerc = (perc - 0.45) / 0.55;
        finalSample *= transitionPerc;
    }
    
    

    return finalSample;
}