#pragma once
#include "fmod.hpp"
#include <array>
#include <iostream>
#include <map>

class SoundManager {
public:
	void InitializeAudio(); // init fmod sound system
	void PlayBulletSFX(); // play sound effect
	void LoadSounds(); // load all sounds
	void UpdateSounds(); // update all fmod sound system
	~SoundManager();

	void PlayBGM(); // play bgm
	void StopBGM();

	void PlayCombatBGM(); // play combat bgm

	// --- Getter / Setter ---
	FMOD::System* GetSystem() const;
	void SetSystem(FMOD::System* sys);

	FMOD::Sound* GetSound1() const;
	void SetSound1(FMOD::Sound* s);

	FMOD::Sound* GetBGM() const;
	void SetBGM(FMOD::Sound* s);

	FMOD::Channel* GetChannel() const;
	void SetChannel(FMOD::Channel* ch);

	FMOD_RESULT GetResult() const;
	void SetResult(FMOD_RESULT res);

	void* GetExtraDriverData() const;
	void SetExtraDriverData(void* data);
private:
	FMOD::System* system; // virtual graphic card/device - virtual sound card
	FMOD::Sound* sound1, * bgm, * combatBGM; // textures
	FMOD::Channel* channel = 0; // scene buffer
	FMOD::Channel* bgmChannel = 0; // scene buffer
	FMOD::Channel* bgmChannel2 = 0; // scene buffer
	FMOD_RESULT result; // HRESULT
	void* extraDriverData = 0; // no important

	static constexpr size_t SFX_SIZE = 1;
	static constexpr size_t BGM_SIZE = 2;
	static constexpr size_t CHANNEL_SIZE = 2;
	std::array<FMOD::Sound*, SFX_SIZE> sfxArray{};
	std::array<FMOD::Sound*, BGM_SIZE> bgmArray{};
	std::array<FMOD::Channel*, CHANNEL_SIZE> channelArray{};
	std::map<FMOD::Sound*, FMOD::Channel*> soundChannelMap;

};