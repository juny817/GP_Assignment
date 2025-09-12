#include "SoundManager.h"
#include <fmod_errors.h>

void SoundManager::InitializeAudio() {
	result = FMOD::System_Create(&system);
	if (result != FMOD_OK)
	{
		std::cout << "SoundManager::InitializeAudio() - System_Create() - Error: " << FMOD_ErrorString(result) << std::endl;
	}
	result = system->init(32, FMOD_INIT_NORMAL, extraDriverData);
	if (result != FMOD_OK)
	{
		std::cout << "SoundManager::InitializeAudio() - init() - Error: " << FMOD_ErrorString(result) << std::endl;
	}
	result = system->createChannelGroup("SFXGroup", &game2SfxGroup);
	if (result != FMOD_OK)
	{
		std::cout << "SoundManager::InitializeAudio() - createChannelGroup() - Error: " << FMOD_ErrorString(result) << std::endl;
	}
	for (auto& ch : game2SfxChannels)
	{
		if (ch)
		{
			ch->setChannelGroup(game2SfxGroup);
		}
	}
}

void SoundManager::LoadSounds() {
	
	const char* sfxPaths[GAME2_SFX_SIZE] = {
			"Assets/audio/woodenBoxBreakSound.mp3",
			"Assets/audio/slimeHitSound.mp3",
			"Assets/audio/gameLost.mp3",
			"Assets/audio/stageWin.mp3",
			"Assets/audio/gameWin.mp3"
	};

	for (size_t i = 0; i < GAME2_SFX_SIZE; ++i) {
		system->createSound(sfxPaths[i], FMOD_DEFAULT, nullptr, &game2SfxArray[i]);
		game2SfxArray[i]->setMode(FMOD_LOOP_OFF);
	}

	const char* bgmPaths[BGM_SIZE] = {
			"Assets/audio/bgm.mp3",
			"Assets/audio/combatBGM.mp3",
			"Assets/audio/gameoverBGM.mp3"
	};

	for (size_t i = 0; i < BGM_SIZE; ++i) {
		system->createStream(bgmPaths[i], FMOD_DEFAULT, nullptr, &bgmArray[i]);
		bgmArray[i]->setMode(FMOD_LOOP_NORMAL);
	}
}

void SoundManager::UpdateSounds() {
	result = system->update();
}

void SoundManager::PlayBGM() {
	if (bgmChannel) {
		bgmChannel->stop();
	}
	result = system->playSound(bgmArray[0], 0, false, &bgmChannel);
	bgmChannel->setVolume(1.0f);
}

void SoundManager::PlayCombatBGM() {
	if (bgmChannel) {
		bgmChannel->stop();
	}
	result = system->playSound(bgmArray[1], 0, false, &bgmChannel);
	bgmChannel->setVolume(0.2f);
}

void SoundManager::PlayGameOverBGM() {
	if (bgmChannel) {
		bgmChannel->stop();
	}
	std::cout << "Game Over" << std::endl;
	result = system->playSound(bgmArray[2], 0, false, &bgmChannel);
	bgmChannel->setVolume(1.0f);
}

void SoundManager::StopBGM() {
	if (bgmChannel) {
		bgmChannel->stop();
	}
}

void SoundManager::PlayBoxBreakSound(const D3DXVECTOR2& soundPos, const D3DXVECTOR2& playerPos) {
	game2SfxGroup->stop();
	result = system->playSound(game2SfxArray[0], 0, false, &game2SfxChannels[0]);
	ApplyPanSound(game2SfxChannels[0], soundPos, playerPos, 0.5f, 1.0f);
}

void SoundManager::PlaySlimeHitSound(const D3DXVECTOR2& soundPos, const D3DXVECTOR2& playerPos) {
	game2SfxGroup->stop();
	result = system->playSound(game2SfxArray[1], 0, false, &game2SfxChannels[1]);
	ApplyPanSound(game2SfxChannels[1], soundPos, playerPos, 1.0f, 2.0f);
}

void SoundManager::PlayGame2LostSound() {
	game2SfxGroup->stop();
	result = system->playSound(game2SfxArray[2], 0, false, &game2SfxChannels[2]);
}

void SoundManager::PlayStageWinSound() {
	game2SfxGroup->stop();
	result = system->playSound(game2SfxArray[3], 0, false, &game2SfxChannels[3]);
}

void SoundManager::PlayGame2WinSound() {
	game2SfxGroup->stop();
	result = system->playSound(game2SfxArray[4], 0, false, &game2SfxChannels[4]);
}

void SoundManager::ApplyPanSound(
	FMOD::Channel* channel, 
	const D3DXVECTOR2& soundPos, 
	const D3DXVECTOR2& playerPos,
	float minVolume,
	float maxVolume)
{
	if (!channel) return;

	float maxDistance = 650.0f;

	// --- determine left or right ---
	float dx = soundPos.x - playerPos.x;
	float pan = dx / maxDistance;
	if (pan < -1.0f) pan = -1.0f;
	if (pan > 1.0f) pan = 1.0f;
	channel->setPan(pan);

	// --- calculate volume ---
	float dxDist = soundPos.x - playerPos.x;
	float dyDist = soundPos.y - playerPos.y;
	float distance = sqrt(dxDist * dxDist + dyDist * dyDist);

	float t = distance / maxDistance;
	if (t > 1.0f) t = 1.0f;

	float volume = maxVolume - t * (maxVolume - minVolume);
	channel->setVolume(volume);
}


SoundManager::~SoundManager() {

	if (bgmChannel) {
		bgmChannel->stop();
		bgmChannel = nullptr;
	}

	for (auto& sfxChannel : game2SfxChannels)
	{
		if (sfxChannel)
		{
			sfxChannel->stop();
			sfxChannel = nullptr;
		}
	}

	for (auto& sfx : game2SfxArray)
	{
		if (sfx)
		{
			sfx->release();
			sfx = nullptr;
		}
	}

	for (auto& bgm : bgmArray)
	{
		if (bgm)
		{
			bgm->release();
			bgm = nullptr;
		}
	}

	if (system) {
		system->close();
		system->release();
		system = nullptr;
	}
}


