#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "osc.h"
#include "wav.h"

int main() 
{

    wavHeader header;
    FILE *wav = fopen("sound.wav", "wb");
    if(!wav){
        return 1;
    }

    uint32_t duration      = 2;
    double   frequency     = 440;
    uint32_t sampleRate    = 44100;
    uint16_t numChannels   = 1;
    uint16_t bitsPerSample = 16;
    uint32_t numSamples    = 44100 * duration;
    
    Oscillator *testOscilator = initOsc(duration, frequency, sampleRate, numChannels, bitsPerSample, numSamples);
    
    writeHeader(&header, wav, sampleRate,  numChannels,  bitsPerSample, numSamples);

    freeOsc(testOscilator);
    fclose(wav);

    return 0;
}
