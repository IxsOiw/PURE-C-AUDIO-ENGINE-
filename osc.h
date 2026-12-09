
#ifndef OSC_H
#define OSC_H

#include <stdint.h>
#include <stdio.h>

typedef double (*WaveFunc)(double phase);

typedef struct {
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
} Oscillator;

Oscillator *initOsc(int32_t duration, double frequency, int32_t sampleRate,
                    int16_t numChannels, int16_t bitsPerSample,
                    int32_t numSamples, int16_t tonSize);

void sampleMemoryAllocation(Oscillator *osc);
void freeOsc(Oscillator *osc);

void generate(Oscillator *osc);
double sineWave(double p);
double triangleWave(double p);
double sawtoothWave(double p);

void Square(Oscillator *osc);

#endif
