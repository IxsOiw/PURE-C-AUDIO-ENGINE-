#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "osc.h"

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

  sampleMemoryAllocation(osc);
  if (!osc->samples) {
    free(osc);
    return NULL;
  }
  osc->wav = fopen("sound.wav", "wb");
  if (!osc->wav) {
    free(osc->samples);
    free(osc);
    return NULL;
  }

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
  if (osc->wav) {
    fclose(osc->wav);
  }
  free(osc->samples);
  free(osc);
}

void Sine(Oscillator *osc) {
  for (int i = 0; i < osc->numSamples; i++) {
    double t = (double)i / osc->sampleRate;
    double wave = 2 * M_PI * osc->frequency;
    osc->samples[i] = (int16_t)(osc->amplituda * sin(wave * t));
  }
  fwrite(osc->samples, sizeof(int16_t), osc->numSamples, osc->wav);
}
// void Traingle(Oscillator *osc) {}
// void Sawtooth(Oscillator *osc) {}
// void Square(Oscillator *osc) {}
