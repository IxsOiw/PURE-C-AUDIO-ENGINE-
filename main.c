#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "osc.h"
#include "wav.h"

int main() {

  wavHeader header;
  FILE *wav = fopen("sound.wav", "wb");
  if (!wav) {
    return 1;
  }

  int32_t duration = 2;
  double frequency = 440;
  int32_t sampleRate = 44100;
  int16_t numChannels = 1;
  int16_t bitsPerSample = 16;
  int32_t numSamples = 44100 * duration;
  int16_t tonSize = 16000;

  Oscillator *testOscilator =
      initOsc(duration, frequency, sampleRate, numChannels, bitsPerSample,
              numSamples, tonSize);

  writeHeader(&header, wav, sampleRate, numChannels, bitsPerSample, numSamples);
  generateSinSamples(testOscilator);

  freeOsc(testOscilator);
  fclose(wav);

  return 0;
}
