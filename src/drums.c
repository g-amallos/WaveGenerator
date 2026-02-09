#include <stdlib.h>
#include <math.h>
#include "instruments.h"

#define M_TAU 6.2831853071795


double drum0(double perc, double dt) {
    return 0*(perc+dt);
}

double drum1(double perc, double dt) {
    double baseFreq=110.0;
    double ret=0;
    double ampBase=0.7, ampNoise=0.3;
    double fct = (1-perc);
    double nampNoise = fct*fct*fct*ampNoise;
    double nampBass = fct*fct*ampBase;
    
    ret += nampBass*sin(M_TAU*baseFreq*dt);
    ret += nampNoise*((double)(rand())/RAND_MAX -0.5);
    return ret;
}


double drumKick(double perc, double dt) {
    // 0.1-0.5
    double baseFreq=110.0;
    double ret=0;
    double ampBase=0.98, ampNoise=0.02;
    double fct = (1-perc)*(1-perc);

    //double nampBass = (1-perc*perc)*ampBase;
    double nampBass = exp2(-8.0*perc)*ampBase;
    double nampNoise = fct*fct*fct*fct*ampNoise;
    
    ret += nampBass*sin(M_TAU*(baseFreq*exp2(-2.5*perc))*dt);
    ret += nampNoise*((double)(rand())/RAND_MAX -0.5);
    return ret;
}

double drumEnvelopeKick(double perc, double dt) {
    double fct = (1-perc)*(1-perc);
    return 0.98*exp2(-8.0*perc)+fct*fct*fct*fct*0.02+0*dt;
}

double drumKick2(double perc, double dt) {
    // 0.1-1.2
    double baseFreq=55.0;
    double ret=0;
    double ampBase=0.4, ampNoise=0.075;
    double fct = (1-perc);
    double s1 = 3*(exp2(perc)-1);
    double nampBass = ampBase*exp2(-s1*s1);
    double nampNoise = fct*fct*fct*fct*fct*ampNoise;
    
    ret += nampBass*(sin(M_TAU*baseFreq*dt)+sin(M_TAU*baseFreq*dt*1.05));
    ret += nampNoise*((double)(rand())/RAND_MAX -0.5);
    return ret;
}

double drumEnvelopeSnare(double perc, double dt) {
    double fct = (1-perc)+0*dt;
    double s1 = 4.5*(exp2(perc)-1);
    return 0.4*exp2(-s1*s1)+fct*fct*fct*0.025*exp2(-8.0*perc);
}

double drumSnare(double perc, double dt) {
    // 0.1-0.5
    double baseFreq=110.0;
    double ret=0;
    double ampBase=0.4, ampNoise=0.05;
    double decay = exp2(-8.0*perc);
    double fct = (1-perc);
    double s1 = 4.5*(exp2(perc)-1);
    double nampBass = ampBase*exp2(-s1*s1);
    double nampNoise = fct*fct*fct*ampNoise*decay;
    
    ret += nampBass*sin(M_TAU*(baseFreq*exp2(-0.66666*perc))*dt);
    ret += nampNoise*((double)(rand())/RAND_MAX -0.5);
    return ret;
}

double drumEnvelopeHiHat(double perc, double dt) {
    return exp2(-10.0*perc)*0.25+0*dt;
}

double drumHiHat(double perc, double dt) {
    // 0.1-0.5
    double decay = exp2(-10.0 * perc);
    double noise = ((double)rand() / RAND_MAX) * 2.0 - 1.0;
    double hf = sin(M_TAU*9000.0*dt)+sin(M_TAU*12000.0*dt);
    return decay * noise * hf * 0.125;
}


double drumEnvelopeCymbal(double perc, double dt) {
    double decay1 = (dt>0.3)?0:exp2(-50*dt)*0.75;
    double decay2 = exp2(-8.0*perc)*0.25;
    return (decay1+decay2)*0.4;
}

double drumCymbal(double perc, double dt) {
    // 0.5-3.0
    double decay1 = (dt>0.3)?0:exp2(-50*dt);
    double decay2 = exp2(-8.0*perc);
    double noise2 = ((double)rand() / RAND_MAX) * 2.0 - 1.0;
    double noise1 = (dt>0.3)?0:((double)rand() / RAND_MAX) * 2.0 - 1.0;
    double hf = sin(M_TAU*9000.0*dt)+sin(M_TAU*12000.0*dt);
    return (decay1*noise1*0.75+noise2*0.25*decay2)*hf*0.2;
}





double drumTest1(double perc, double dt) {
    // 0.1-0.5
    double baseFreq=55.0;
    double ret=0;
    double ampBase=0.98, ampNoise=0.02;
    double fct = (1-perc)*(1-perc);

    //double nampBass = (1-perc*perc)*ampBase;
    double nampBass = exp2(-8.0*perc)*ampBase;
    double nampNoise = fct*fct*fct*fct*ampNoise;
    
    ret += nampBass*sin(M_TAU*(baseFreq*exp2(-2*perc))*dt);
    ret += nampNoise*((double)(rand())/RAND_MAX -0.5);
    return ret;
}