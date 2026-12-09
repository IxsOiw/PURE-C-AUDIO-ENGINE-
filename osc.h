
#ifndef OSC_H
#define OSC_H


#include <stdint.h>

typedef struct 
{
    uint16_t        amplituda;
    uint32_t        duration;
    double          frequency;
    uint32_t        sampleRate;
    uint16_t        numChannels;
    uint16_t        bitsPerSample;
    uint32_t        numSamples;
    int16_t         *samples;

}Oscillator;

Oscillator* initOsc(uint32_t duration, double frequency, uint32_t sampleRate, 
             uint16_t numChannels, uint16_t bitsPerSample, uint32_t numSamples);

void sampleMemoryAllocation(Oscillator *osc);
void freeOsc(Oscillator *osc );

#endif 
