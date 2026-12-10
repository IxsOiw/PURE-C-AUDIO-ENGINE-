
#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "osc.h"

#include "wav.h"

AudioData *initAudioData(int32_t duration, double frequency,
                         int16_t numChannels, int16_t bitsPerSample,
                         int32_t numSamples, int16_t tonSize) {
  AudioData *audioData = malloc(sizeof(AudioData));
  if (!audioData) {
    return NULL;
  }

  audioData->duration = duration;
  audioData->frequency = frequency;
  audioData->numChannels = numChannels;
  audioData->bitsPerSample = bitsPerSample;
  audioData->numSamples = numSamples;
  audioData->tonSize = tonSize;

  return audioData;
}

Buffer *initBuffer(size_t size) {
  Buffer *buffer = malloc(sizeof(Buffer));
  if (!buffer)
    return NULL;

  buffer->data = calloc(size, sizeof(int16_t));
  if (!buffer->data) {
    free(buffer);
    return NULL;
  }
  buffer->size = size;
  return buffer;
}

WaveParam *initWaveParam(int32_t sampleRate, size_t tableSize) {
  WaveParam *w = malloc(sizeof(WaveParam));
  if (!w)
    return NULL;

  w->table = malloc(tableSize * sizeof(float));
  if (!w->table) {
    free(w);
    return NULL;
  }
  for (size_t i = 0; i < tableSize; i++)
    w->table[i] = sinf(2.0f * (float)M_PI * (float)i / (float)tableSize);

  w->sampleRate = sampleRate;
  w->tableSize = tableSize;
  w->phase = 0.0;
  w->phaseIncrement = 0.0;
  return w;
}

File *initFile(const char *filename) {
  File *file = malloc(sizeof(File));
  if (!file) {
    return NULL;
  }

  file->filename = strdup(filename);
  if (!file->filename) {
    free(file);
    return NULL;
  }

  file->file = NULL;

  return file;
}

WaveType *initWaveType(WaveFunc wave, const char *name) {
  WaveType *waveType = malloc(sizeof(WaveType));
  if (!waveType) {
    return NULL;
  }

  waveType->wave = wave;
  waveType->name = strdup(name);
  if (!waveType->name) {
    free(waveType);
    return NULL;
  }

  return waveType;
}

void freeOsc(Oscillator *osc) {
  if (!osc)
    return;
  if (osc->waveParam) {
    free(osc->waveParam->table);
    free(osc->waveParam);
  }
  if (osc->wavetype) {
    free((char *)osc->wavetype->name);
    free(osc->wavetype);
  }
  if (osc->file) {
    if (osc->file->file)
      fclose(osc->file->file);
    free(osc->file->filename);
    free(osc->file);
  }
  if (osc->block) {
    free(osc->block->data);
    free(osc->block);
  }
  free(osc->audioData);
  free(osc);
}

Oscillator *initOsc(int32_t duration, double frequency, int32_t sampleRate,
                    int16_t numChannels, int16_t bitsPerSample,
                    int32_t numSamples, int16_t tonSize) {
  if (numChannels < 1 || tonSize < 1)
    return NULL;

  Oscillator *osc = calloc(1, sizeof(Oscillator));
  if (!osc)
    return NULL;

  osc->audioData = initAudioData(duration, frequency, numChannels,
                                 bitsPerSample, numSamples, tonSize);
  if (!osc->audioData)
    goto fail;

  osc->block = initBuffer(1024 * (size_t)numChannels);
  if (!osc->block)
    goto fail;

  osc->file = initFile("output.wav");
  if (!osc->file)
    goto fail;

  osc->wavetype = initWaveType(sineWave, "sine");
  if (!osc->wavetype)
    goto fail;

  osc->waveParam = initWaveParam(sampleRate, (size_t)tonSize);
  if (!osc->waveParam)
    goto fail;

  return osc;

fail:
  freeOsc(osc);
  return NULL;
}

void generate(Oscillator *osc) {

  // check if osc, file, buffer and wave function are valid
  if (!osc || !osc->audioData || !osc->block || !osc->file ||
      !osc->file->file || !osc->wavetype || !osc->wavetype->wave ||
      !osc->waveParam) {
    return;
  }

  AudioData *a = osc->audioData;
  WaveParam *w = osc->waveParam;
  FILE *f = osc->file->file;

  if (a->bitsPerSample != 16 || a->numChannels < 1) {
    return;
  }

  size_t channels = (size_t)a->numChannels;
  size_t blockFrames = osc->block->size / channels;
  size_t totalFrames = (size_t)a->numSamples;
  if (blockFrames == 0) {
    return;
  }

  // write wav header to file
  wavHeader header = {0};
  writeHeader(&header, f, w->sampleRate, a->numChannels, a->bitsPerSample);
  header.totalDataBytes = 0;

  // phase and phase increment for waveform generation
  w->phase = 0.0;
  w->phaseIncrement = (a->frequency * (double)w->tableSize) / w->sampleRate;

  // Loop through the samples in blocks and generate the waveform
  for (size_t i = 0; i < totalFrames; i += blockFrames) {
    size_t currentBloc = blockFrames; // default to blockFrames
    if (i + blockFrames > totalFrames) {
      currentBloc = totalFrames - i;
    }
    for (size_t j = 0; j < currentBloc; j++) {
      int16_t v =
          (int16_t)lrint(0.8 * 32767.0 * osc->wavetype->wave(osc, w->phase));
      for (size_t c = 0; c < channels; c++)
        osc->block->data[j * channels + c] = v;

      w->phase += w->phaseIncrement;
      if (w->phase >= (double)w->tableSize) {
        w->phase -= (double)w->tableSize;
      }
    }

    // Write the generated samples to the file and update totalDataBytes
    size_t want = currentBloc * channels;
    size_t written = fwrite(osc->block->data, sizeof(int16_t), want, f);
    header.totalDataBytes += (uint32_t)(written * sizeof(int16_t));
    if (written != want) {
      break; // write error
    }
  }

  // Update the header with the correct sizes and write it back to the file
  header.chunkSize = 36 + header.totalDataBytes;
  fseek(f, 4, SEEK_SET);
  fwrite(&header.chunkSize, sizeof(uint32_t), 1, f);
  fseek(f, 40, SEEK_SET);
  fwrite(&header.totalDataBytes, sizeof(uint32_t), 1, f);
  fflush(f);
}

double sineWave(const Oscillator *osc, double p) {
  const WaveParam *w = osc->waveParam;
  size_t index0 = (size_t)p;
  size_t index1 = (index0 + 1) % w->tableSize;
  double frac = p - (double)index0;

  return w->table[index0] + frac * (w->table[index1] - w->table[index0]);
}

double sawtoothWave(const Oscillator *osc, double p) {
  double normPhase = p / (double)osc->waveParam->tableSize;
  return 2.0 * (normPhase - floor(normPhase + 0.5));
}

double triangleWave(const Oscillator *osc, double p) {
  double saw = sawtoothWave(osc, p);
  return 2.0 * fabs(saw) - 1.0;
}
