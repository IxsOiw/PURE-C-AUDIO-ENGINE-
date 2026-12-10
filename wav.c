#include <stdio.h>
#include <string.h>

#include "wav.h"

void writeHeader(wavHeader *header, FILE *file, uint32_t sampleRate,
                 uint16_t numChannels, uint16_t bitsPerSample) {
  memcpy(header->chunkID, "RIFF", 4);
  memcpy(header->format, "WAVE", 4);
  memcpy(header->subchunk1ID, "fmt ", 4);
  memcpy(header->subchunk2ID, "data", 4);

  header->subchunk1Size = 16;
  header->audioFormat = 1;
  header->numChannels = numChannels;
  header->sampleRate = sampleRate;
  header->bitsPerSample = bitsPerSample;
  header->blockAlign = numChannels * (bitsPerSample / 8);
  header->byteRate = sampleRate * header->blockAlign;
  header->subchunk2Size = 0;  // numSamples * header->blockAlign;
  header->chunkSize = 0;      // 36 + header->subchunk2Size;
  header->totalDataBytes = 0; // total bytes of data written to file

  fwrite(header, sizeof(wavHeader), 1, file);
}
