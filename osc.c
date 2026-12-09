#include <stdint.h>
#include <stdlib.h>

#include "osc.h"


Oscillator* initOsc(uint32_t duration, double frequency, uint32_t sampleRate, 
             uint16_t numChannels, uint16_t bitsPerSample, uint32_t numSamples)
{
    Oscillator *osc = malloc(sizeof(Oscillator));
    if(!osc) 
    {
        return NULL;
    }

    osc->duration      = duration;
    osc->frequency     = frequency;
    osc->sampleRate    = sampleRate;
    osc->numChannels   = numChannels;
    osc->bitsPerSample = bitsPerSample;
    osc->numSamples    = numSamples;
    osc->amplituda = 65535; 

    sampleMemoryAllocation(osc);
    if(!osc->samples) 
    {
        free(osc);
        return NULL;
    }
    
    return osc;
}

void sampleMemoryAllocation(Oscillator *osc)
{
    if (!osc) 
    {
        return;
    }
    osc->samples = malloc(sizeof(int16_t) * osc->numSamples);
}

void freeOsc(Oscillator *osc)
{
    if (!osc) 
    {
        return;
    }
    free(osc->samples);
    free(osc);
}
