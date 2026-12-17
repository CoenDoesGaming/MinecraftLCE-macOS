#include "stdafx.h"
#include "Common/Audio/SoundEngine.h"

SoundEngine::SoundEngine() = default;
void SoundEngine::destroy() {}
void SoundEngine::play(int, float, float, float, float, float) {}
void SoundEngine::playStreaming(const std::wstring &, float, float, float, float, float, bool) {}
void SoundEngine::playUI(int, float, float) {}
void SoundEngine::playMusicTick() {}
void SoundEngine::updateMusicVolume(float) {}
void SoundEngine::updateSystemMusicPlaying(bool) {}
void SoundEngine::updateSoundEffectVolume(float) {}
void SoundEngine::init(Options *) {}
void SoundEngine::tick(std::shared_ptr<Mob> *, float) {}
void SoundEngine::add(const std::wstring &, File *) {}
void SoundEngine::addMusic(const std::wstring &, File *) {}
void SoundEngine::addStreaming(const std::wstring &, File *) {}
char *SoundEngine::ConvertSoundPathToName(const std::wstring &, bool) { static char name[] = ""; return name; }
void SoundEngine::SetStreamingSounds(int, int, int, int, int, int, int) {}
void SoundEngine::updateMiles() {}
void SoundEngine::playMusicUpdate() {}
bool SoundEngine::isStreamingWavebankReady() { return false; }
int SoundEngine::getMusicID(int) { return -1; }
int SoundEngine::getMusicID(const std::wstring &) { return -1; }
