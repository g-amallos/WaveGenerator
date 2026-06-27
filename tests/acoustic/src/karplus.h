#ifndef H_KARPLUS
#define H_KARPLUS

#include <stdlib.h>
#include <time.h>
#include <math.h>


typedef struct {
    float* buffer;
    int size;
    int index;
    float feedback;
    float last_out;
} KSString;


KSString* create_string(float frequency, int sample_rate, float decay);
float process_sample(KSString* s);
void free_string(KSString* s);


#endif