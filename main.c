
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "wav.h"

int main() 
{

    wavHeader header;
    FILE *wav = fopen("sound.wav", "wb");
    if(!wav){
        return 1;
    }

    uint32_t sampleRate = 44100;
    uint16_t numChannels = 1;
    uint16_t bitsPerSample = 16;
    uint32_t numSamples = 44100;

    writeHeader(&header, wav, sampleRate,  numChannels,  bitsPerSample, numSamples);
    fclose(wav);

    return 0;
}
