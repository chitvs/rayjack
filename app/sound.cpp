#include "sound.h"

#include <cmath>
#include <cstdlib>

#include "raylib.h"

// All the sounds are made here from simple waves, so there are no audio files.

const int sampleRate = 44100;
const float pi = 3.14159265f;

bool soundReady = false;
Sound cardSound;
Sound chipSound;
Sound winSound;
Sound loseSound;

// a sine with a bit of its octave, for a softer "bell" note
float note(float freq, float t) {
    return 0.7f * std::sin(2 * pi * freq * t) + 0.3f * std::sin(4 * pi * freq * t);
}

// builds a sound from a function of time, in seconds
template <typename F>
Sound makeSound(float seconds, F wave) {
    int frames = static_cast<int>(seconds * sampleRate);
    short* data = static_cast<short*>(MemAlloc(frames * sizeof(short)));
    for (int i = 0; i < frames; i++) {
        float v = wave(static_cast<float>(i) / sampleRate);
        if (v > 1) v = 1;
        if (v < -1) v = -1;
        data[i] = static_cast<short>(v * 32000);
    }

    Wave w = {};
    w.frameCount = frames;
    w.sampleRate = sampleRate;
    w.sampleSize = 16;
    w.channels = 1;
    w.data = data;

    Sound s = LoadSoundFromWave(w);
    UnloadWave(w);
    return s;
}

void initSound() {
    if (!IsAudioDeviceReady()) {
        return;
    }

    // a card on the felt: a short burst of noise
    float smooth = 0;
    cardSound = makeSound(0.08f, [&smooth](float t) {
        float noise = std::rand() / static_cast<float>(RAND_MAX) * 2 - 1;
        smooth = smooth * 0.6f + noise * 0.4f;
        return smooth * std::exp(-t * 70) * 0.9f;
    });

    // a chip: two quick clicks
    chipSound = makeSound(0.12f, [](float t) {
        float a = std::sin(2 * pi * 2600 * t) * std::exp(-t * 90);
        float t2 = t - 0.045f;
        float b = t2 > 0 ? std::sin(2 * pi * 3100 * t2) * std::exp(-t2 * 90) : 0;
        return (a + b) * 0.35f;
    });

    // a win: three rising notes
    winSound = makeSound(0.5f, [](float t) {
        float freq = t < 0.12f ? 523.25f : (t < 0.24f ? 659.25f : 783.99f);
        float start = t < 0.12f ? 0 : (t < 0.24f ? 0.12f : 0.24f);
        return note(freq, t) * std::exp(-(t - start) * 8) * 0.4f;
    });

    // a loss: two falling notes
    loseSound = makeSound(0.45f, [](float t) {
        float freq = t < 0.18f ? 392.0f : 293.66f;
        float start = t < 0.18f ? 0 : 0.18f;
        return note(freq, t) * std::exp(-(t - start) * 7) * 0.35f;
    });

    soundReady = true;
}

void closeSound() {
    if (!soundReady) {
        return;
    }
    UnloadSound(cardSound);
    UnloadSound(chipSound);
    UnloadSound(winSound);
    UnloadSound(loseSound);
    soundReady = false;
}

void playCard() {
    if (soundReady) {
        PlaySound(cardSound);
    }
}

void playChip() {
    if (soundReady) {
        PlaySound(chipSound);
    }
}

void playWin() {
    if (soundReady) {
        PlaySound(winSound);
    }
}

void playLose() {
    if (soundReady) {
        PlaySound(loseSound);
    }
}
