#include <math.h>
#include <stddef.h>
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
  osc->samples = NULL;
  osc->file = NULL;
  osc->wave = NULL;
  for (int i = 0; i < 1024; i++) {
    osc->block[i] = sin((2.0 * M_PI * i) / 1024.0);
  }

  osc->blockSize = sizeof(osc->block) / sizeof(osc->block[0]);

  return osc;
}

void sampleMemoryAllocation(Oscillator *osc) {
  if (!osc) {
    return;
  }
  osc->samples = malloc(sizeof(int16_t) * osc->blockSize);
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
  double phaseIncrement = (osc->frequency * 1024) / osc->sampleRate;

  for (int i = 0; i < osc->numSamples; i += osc->blockSize) {
    size_t currentBloc = osc->blockSize;
    if (i + osc->blockSize > osc->numSamples) {
      currentBloc = osc->numSamples - i;
    }
    for (size_t j = 0; j < currentBloc; j++) {
      osc->samples[j] = (int16_t)round(osc->amplituda * osc->wave(osc, phase));

      phase += phaseIncrement;
      if (phase >= 1024) {
        phase -= 1024;
      }
    }
    size_t written =
        fwrite(osc->samples, sizeof(int16_t), currentBloc, osc->file);
    header.totalDataBytes += written * sizeof(int16_t);
  }

  header.chunkSize = 36 + header.totalDataBytes;
  fseek(osc->file, 4, SEEK_SET);
  fwrite(&header.chunkSize, sizeof(uint32_t), 1, osc->file);
  fseek(osc->file, 40, SEEK_SET);
  fwrite(&header.totalDataBytes, sizeof(uint32_t), 1, osc->file);
  free(osc->samples);
  osc->samples = NULL;
}

double sineWave(const Oscillator *osc, double p) {
  int index0 = (int)p;
  int index1 = (index0 + 1) % 1024;
  double frac = p - index0;

  return osc->block[index0] + frac * (osc->block[index1] - osc->block[index0]);
}

double sawtoothWave(const Oscillator *osc, double p) {
  (void)osc;
  double normPhase = p / 1024.0;
  return 2.0 * (normPhase - floor(normPhase + 0.5));
}

double triangleWave(const Oscillator *osc, double p) {
  double saw = sawtoothWave(osc, p);
  return 2.0 * fabs(saw) - 1.0;
}
