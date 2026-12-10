
#ifndef OSC_H
#define OSC_H

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

typedef struct Oscillator Oscillator;
typedef double (*WaveFunc)(const Oscillator *, double);

typedef struct Oscillator {
  uint16_t amplituda;
  int32_t duration;
  double frequency;
  int32_t sampleRate;
  int16_t numChannels;
  int16_t bitsPerSample;
  int32_t numSamples;
  int16_t *samples;
  int16_t sizeofton;
  FILE *file;
  WaveFunc wave;
  double block[1024];
  size_t blockSize;

} Oscillator;

Oscillator *initOsc(int32_t duration, double frequency, int32_t sampleRate,
                    int16_t numChannels, int16_t bitsPerSample,
                    int32_t numSamples, int16_t tonSize);

void sampleMemoryAllocation(Oscillator *osc);
void freeOsc(Oscillator *osc);

void generate(Oscillator *osc);
double sineWave(const Oscillator *osc, double p);
double triangleWave(const Oscillator *osc, double p);
double sawtoothWave(const Oscillator *osc, double p);

#endif
