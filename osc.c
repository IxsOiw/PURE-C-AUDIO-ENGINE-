#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "osc.h"

#include "wav.h"

Oscillator *initOsc(int32_t duration, double frequency, int32_t sampleRate,
                    int16_t numChannels, int16_t bitsPerSample,
                    int32_t numSamples, int16_t tonSize) {
  Oscillator *osc = malloc(sizeof(Oscillator));
  if (!osc) {
    return NULL;
  }

  osc->duration = duration;
  osc->frequency = frequency;
  osc->sampleRate = sampleRate;
  osc->numChannels = numChannels;
  osc->bitsPerSample = bitsPerSample;
  osc->numSamples = numSamples;
  osc->sizeofton = tonSize;
  osc->amplituda = (1 << (bitsPerSample - 1)) - 1;

  return osc;
}

void sampleMemoryAllocation(Oscillator *osc) {
  if (!osc) {
    return;
  }
  osc->samples = malloc(sizeof(int16_t) * osc->numSamples);
}

void freeOsc(Oscillator *osc) {
  if (!osc) {
    return;
  }
  if (osc->file) {
    fclose(osc->file);
  }
  free(osc->samples);
  free(osc);
}

void generate(Oscillator *osc) {
  wavHeader header;
  sampleMemoryAllocation(osc);
  writeHeader(&header, osc->file, osc->sampleRate, osc->numChannels,
              osc->bitsPerSample, osc->numSamples);

  for (int i = 0; i < osc->numSamples; i++) {
    double t = (double)i / osc->sampleRate;
    double p = t * osc->frequency;
    osc->samples[i] = (int16_t)(osc->amplituda * osc->wave(p));
  }
  fwrite(osc->samples, sizeof(int16_t), osc->numSamples, osc->file);
  free(osc->samples);
}

double sineWave(double p) { return sin(2 * M_PI * p); }
double sawtoothWave(double p) { return 2 * (p - floor(p + 0.5)); }
double triangleWave(double p) {
  p += 0.25;
  return 2 * fabs(2 * (p - floor(p + 0.5))) - 1;
}
