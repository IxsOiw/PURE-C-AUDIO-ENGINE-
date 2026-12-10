#ifndef WAV_H
#define WAV_H

#include <stdint.h>
#include <stdio.h>

#pragma pack(push, 1)
typedef struct {
  char chunkID[4];    // RIFF
  uint32_t chunkSize; // size of bites after riff -> 36 subchunk2Size
  char format[4];     // WAVE

  char subchunk1ID[4];    // "fmt "
  uint32_t subchunk1Size; // size of block fmt  -> 16
  uint16_t audioFormat;   // 1 for uint16_t
  uint16_t numChannels;   // 1 = mono, 2 = stereo
  uint32_t sampleRate;    // 44100 or 48000
  uint32_t byteRate; // sampleRate * numChannels * (bitsPerSample / 8) -> bytes
                     // for 1s
  uint16_t blockAlign; // numChannels * (bitsPerSample / 8) -> bytes for 1 frame
  uint16_t bitsPerSample; // 16 bits

  char subchunk2ID[4];     // "data"
  uint32_t subchunk2Size;  // numSamples * numChannels * (bitsPerSample / 8)
  uint32_t totalDataBytes; // total bytes of data written to file
} wavHeader;
#pragma pack(pop)

void writeHeader(wavHeader *header, FILE *file, uint32_t sampleRate,
                 uint16_t numChannels, uint16_t bitsPerSample,
                 uint32_t numSamples);

#endif
