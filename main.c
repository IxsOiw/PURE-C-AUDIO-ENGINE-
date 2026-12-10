#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "osc.h"

int main() {

  int32_t duration = 10;
  double frequency = 440;
  int32_t sampleRate = 44100;
  int16_t numChannels = 1;
  int16_t bitsPerSample = 16;
  int32_t numSamples = 44100 * duration;
  int16_t tonSize = 16000;

  Oscillator *testOscilator =
      initOsc(duration, frequency, sampleRate, numChannels, bitsPerSample,
              numSamples, tonSize);

  WaveFunc waves[] = {sineWave, triangleWave, sawtoothWave};
  const char *names[] = {"sine.wav", "triangle.wav", "sawtooth.wav"};
  int count = sizeof(waves) / sizeof(waves[0]);

  for (int i = 0; i < count; i++) {
    testOscilator->wave = waves[i];
    testOscilator->file = fopen(names[i], "wb");
    if (testOscilator->file == NULL) {
      printf("FILE OPEN: ERROR%s\n", names[i]);
      continue;
    }
    generate(testOscilator);
    fclose(testOscilator->file);
    testOscilator->file = NULL;
  }

  freeOsc(testOscilator);

  return 0;
}
