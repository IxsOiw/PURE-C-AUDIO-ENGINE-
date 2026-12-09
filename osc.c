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

  osc->Sine = fopen("Sine.wav", "wb");
  osc->Traingle = fopen("Traingle.wav", "wb");
  osc->Sawtooth = fopen("Sawtooth.wav", "wb");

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
  if (osc->Sine) {
    fclose(osc->Sine);
  }
  if (osc->Traingle) {
    fclose(osc->Traingle);
  }
  if (osc->Sawtooth) {
    fclose(osc->Sawtooth);
  }
  free(osc->samples);
  free(osc);
}

void Sine(Oscillator *osc) {
  wavHeader header;
  sampleMemoryAllocation(osc);
  writeHeader(&header, osc->Sine, osc->sampleRate, osc->numChannels,
              osc->bitsPerSample, osc->numSamples);

  for (int i = 0; i < osc->numSamples; i++) {
    double t = (double)i / osc->sampleRate;
    double wave = 2 * M_PI * osc->frequency;
    osc->samples[i] = (int16_t)(osc->amplituda * sin(wave * t));
  }
  fwrite(osc->samples, sizeof(int16_t), osc->numSamples, osc->Sine);
  free(osc->samples);
}

void Traingle(Oscillator *osc) {
  wavHeader header;
  sampleMemoryAllocation(osc);
  writeHeader(&header, osc->Traingle, osc->sampleRate, osc->numChannels,
              osc->bitsPerSample, osc->numSamples);

  for (int i = 0; i < osc->numSamples; i++) {
    double t = (double)i / osc->sampleRate;
    double p = t * osc->frequency + 0.25;
    osc->samples[i] =
        (int16_t)(osc->amplituda * (2 * fabs(2 * (p - floor(p + 0.5))) - 1));
  }

  fwrite(osc->samples, sizeof(int16_t), osc->numSamples, osc->Traingle);
}

void Sawtooth(Oscillator *osc) {
  wavHeader header;
  sampleMemoryAllocation(osc);
  writeHeader(&header, osc->Sawtooth, osc->sampleRate, osc->numChannels,
              osc->bitsPerSample, osc->numSamples);
  for (int i = 0; i < osc->numSamples; i++) {
    double t = (double)i / osc->sampleRate;
    osc->samples[i] =
        (int16_t)(osc->amplituda *
                  (2 * (t * osc->frequency - floor(t * osc->frequency + 0.5))));
  }
  fwrite(osc->samples, sizeof(int16_t), osc->numSamples, osc->Sawtooth);
}
// void Square(Oscillator *osc) {}
