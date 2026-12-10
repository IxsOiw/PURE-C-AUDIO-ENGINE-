#ifndef OSC_H
#define OSC_H

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

typedef struct Oscillator Oscillator;
typedef double (*WaveFunc)(const Oscillator *, double);

// Structure to hold audio parameters defined by the user
typedef struct user {
  int32_t duration;
  double frequency;
  int16_t numChannels;
  int16_t bitsPerSample;
  int32_t numSamples;
  int16_t tonSize; // wavetable size
} AudioData;

AudioData *initAudioData(int32_t duration, double frequency,
                         int16_t numChannels, int16_t bitsPerSample,
                         int32_t numSamples, int16_t tonSize);

// Structure to hold buffer informations
typedef struct Buffer {
  int16_t *data;
  size_t size; // number of int16_t values (frames * channels)
} Buffer;

Buffer *initBuffer(size_t size);

// Structure to hold file information
typedef struct file {
  FILE *file;
  char *filename;
} File;

File *initFile(const char *filename);

// Structure to hold waveform type and name
typedef struct WaveType {
  WaveFunc wave;
  const char *name;
} WaveType;

WaveType *initWaveType(WaveFunc wave, const char *name);

// Structure to hold WaveTable parameters for waveform generation
typedef struct WaveParam {
  int32_t sampleRate;
  float *table;
  size_t tableSize;
  double phase;
  double phaseIncrement;
} WaveParam;

WaveParam *initWaveParam(int32_t sampleRate, size_t tableSize);

// Structure to hold oscillator parameters
struct Oscillator {
  Buffer *block;
  AudioData *audioData;
  File *file;
  WaveType *wavetype;
  WaveParam *waveParam;
};

Oscillator *initOsc(int32_t duration, double frequency, int32_t sampleRate,
                    int16_t numChannels, int16_t bitsPerSample,
                    int32_t numSamples, int16_t tonSize);
void freeOsc(Oscillator *osc);

void generate(Oscillator *osc);

// Waveform functions (p = position in the table, 0 .. tableSize)
double sineWave(const Oscillator *osc, double p);
double triangleWave(const Oscillator *osc, double p);
double sawtoothWave(const Oscillator *osc, double p);

#endif
