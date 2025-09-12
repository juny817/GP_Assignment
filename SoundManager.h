#pragma once
#include "fmod.hpp"
#include <array>
#include <iostream>
#include <d3dx9math.h>

class SoundManager {
public:
	void InitializeAudio(); // init fmod sound system
	void LoadSounds(); // load all sounds
	void UpdateSounds(); // update all fmod sound system
	~SoundManager();
	void ApplyPanSound(
		FMOD::Channel* channel, 
		const D3DXVECTOR2& soundPos, 
		const D3DXVECTOR2& playerPos,
		float minVolume,
		float maxVolume
	);

	void PlayBGM(); // play bgm
	void PlayCombatBGM(); // play combat bgm
	void PlayGameOverBGM(); // play combat bgm
	void StopBGM();

	// Game 2
	void PlayBoxBreakSound(const D3DXVECTOR2& soundPos, const D3DXVECTOR2& playerPos); // play sound effect
	void PlaySlimeHitSound(const D3DXVECTOR2& soundPos, const D3DXVECTOR2& playerPos);
	void PlayGame2LostSound();
	void PlayStageWinSound();
	void PlayGame2WinSound();
private:
	FMOD::System* system = {}; // virtual graphic card/device - virtual sound card
	FMOD_RESULT result = {}; // HRESULT
	void* extraDriverData = 0; // not important

	// Game 2
	FMOD::Channel* bgmChannel = 0; 
	
	static constexpr size_t GAME2_SFX_SIZE = 5;
	static constexpr size_t BGM_SIZE = 3;
	
	std::array<FMOD::Sound*, GAME2_SFX_SIZE> game2SfxArray = {};
	std::array<FMOD::Channel*, GAME2_SFX_SIZE> game2SfxChannels = {};
	FMOD::ChannelGroup* game2SfxGroup = {};

	std::array<FMOD::Sound*, BGM_SIZE> bgmArray = {};
};