#pragma once

// Call after InitAudioDevice / before CloseAudioDevice.
// Without an audio device every play function does nothing.
void initSound();
void closeSound();

void playCard();
void playChip();
void playWin();
void playLose();
