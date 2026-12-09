#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "osc.h"

#include "wav.h"

static double sineLut[TABLE_SIZE];
static int lutInitialized = 0;

static void initLutIfNeeded(void) {
  if (lutInitialized) {
    return;
  }
  for (int i = 0; i < TABLE_SIZE; i++) {
    sineLut[i] = sin((2.0 * M_PI * i) / TABLE_SIZE);
  }
  lutInitialized = 1;
}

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
  osc->samples = NULL;
  osc->file = NULL;
  osc->wave = NULL;

  if (!lutInitialized) {
    initLutIfNeeded();
  }
  lutInitialized = 1;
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
  if (!osc || !osc->file || !osc->wave) {
    return;
  }

  wavHeader header;
  sampleMemoryAllocation(osc);
  if (!osc->samples) {
    return;
  }

  writeHeader(&header, osc->file, osc->sampleRate, osc->numChannels,
              osc->bitsPerSample, osc->numSamples);

  double phase = 0.0;
  double phaseIncrement = (osc->frequency * TABLE_SIZE) / osc->sampleRate;

  for (int i = 0; i < osc->numSamples; i++) {
    osc->samples[i] = (int16_t)round(osc->amplituda * osc->wave(phase));

    phase += phaseIncrement;
    if (phase >= TABLE_SIZE) {
      phase -= TABLE_SIZE;
    }
  }

  fwrite(osc->samples, sizeof(int16_t), osc->numSamples, osc->file);
  free(osc->samples);
  osc->samples = NULL;
}

double sineWave(double p) {
  int index0 = (int)p;
  int index1 = (index0 + 1) % TABLE_SIZE;
  double frac = p - index0;

  return sineLut[index0] + frac * (sineLut[index1] - sineLut[index0]);
}

double sawtoothWave(double p) {
  double norm = p / (double)TABLE_SIZE; // 0.0 až < 1.0
  return 2.0 * norm - 1.0;
}

double triangleWave(double p) {
  double norm = p / (double)TABLE_SIZE;
  return 2.0 * fabs(2.0 * norm - 1.0) - 1.0;
}
