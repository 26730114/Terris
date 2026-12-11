#pragma once

enum Sfx { SFX_MOVE, SFX_ROTATE, SFX_DROP, SFX_LOCK, SFX_CLEAR, SFX_TETRIS, SFX_HOLD, SFX_OVER, SFX_SELECT, SFX_LEVEL, SFX_COUNT };

void initSound();
void playSfx(Sfx s);
void startMusic();
void stopMusic();
void updateMusic();
void toggleMute();
bool isMuted();
bool soundAvailable();
