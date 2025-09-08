#include "SoundManager.h"

void SoundManager::InitializeAudio() {
	result = FMOD::System_Create(&system);
	if (result != FMOD_OK)
	{
		std::cout << "FMOD create error: " << result << std::endl;
	}
	result = system->init(32, FMOD_INIT_NORMAL, extraDriverData);
	if (result != FMOD_OK)
	{
		std::cout << "FMOD init error: " << result << std::endl;
	}
}

void SoundManager::LoadSounds() {
	result = system->createSound("Assets/audio/bulletSFX.wav", FMOD_DEFAULT, 0, &sound1);
	result = sound1->setMode(FMOD_LOOP_OFF);
	if (result != FMOD_OK)
	{
		std::cout << "FMOD not found error: " << result << std::endl;
	}

	result = system->createStream("Assets/audio/bgm.mp3", FMOD_DEFAULT, 0, &bgm);
	result = bgm->setMode(FMOD_LOOP_NORMAL);
	if (result != FMOD_OK)
	{
		std::cout << "FMOD not found error: " << result << std::endl;
	}

	result = system->createStream("Assets/audio/combatBGM.mp3", FMOD_DEFAULT, 0, &combatBGM);
	result = combatBGM->setMode(FMOD_LOOP_NORMAL);
	if (result != FMOD_OK)
	{
		std::cout << "FMOD not found error: " << result << std::endl;
	}

	const char* sfxPaths[SFX_SIZE] = {
			"Assets/audio/bulletSFX.wav",
	};

	for (size_t i = 0; i < SFX_SIZE; ++i) {
		system->createSound(sfxPaths[i], FMOD_DEFAULT, nullptr, &sfxArray[i]);
		sfxArray[i]->setMode(FMOD_LOOP_OFF);
	}

	const char* bgmPaths[BGM_SIZE] = {
			"Assets/audio/bgm.mp3",
			"Assets/audio/combatBGM.mp3"
	};

	for (size_t i = 0; i < BGM_SIZE; ++i) {
		system->createStream(bgmPaths[i], FMOD_DEFAULT, nullptr, &bgmArray[i]);
		bgmArray[i]->setMode(FMOD_LOOP_NORMAL);
	}

	channelArray.fill(nullptr);

	for (auto& sfx : sfxArray) {
		soundChannelMap[sfx] = channelArray[0];
	}

	for (auto& bgm : bgmArray) {
		soundChannelMap[bgm] = channelArray[1];
	}
}

void SoundManager::UpdateSounds() {
	result = system->update();
}

void SoundManager::PlayBulletSFX() {
	/*result = system->playSound(sound1, 0, false, &channel);
	channel->setVolume(0.5f);*/
	FMOD::Channel* ch = nullptr;
	auto it = soundChannelMap.find(sfxArray[0]);
	if (it != soundChannelMap.end()) {
		ch = it->second;
		ch->stop();
	}
	result = system->playSound(sfxArray[0], 0, false, &ch);
	ch->setVolume(0.3f);
	soundChannelMap[sfxArray[0]] = ch;
}

void SoundManager::PlayBGM() {
	/*bgmChannel->stop();
	result = system->playSound(bgm, 0, false, &bgmChannel);
	bgmChannel->setVolume(0.5f);*/
	FMOD::Channel* ch = nullptr;
	auto it = soundChannelMap.find(bgmArray[0]);
	if (it != soundChannelMap.end()) {
		ch = it->second;
		ch->stop();
	}
	result = system->playSound(bgmArray[0], 0, false, &ch);
	ch->setVolume(0.3f);
	soundChannelMap[bgmArray[0]] = ch;
}

void SoundManager::StopBGM() {
	if (bgmChannel)
	{
		bgmChannel->stop();
	}
	if (bgmChannel2)
	{
		bgmChannel2->stop();
	}
}

void SoundManager::PlayCombatBGM() {
	/*bgmChannel->stop();
	result = system->playSound(combatBGM, 0, false, &bgmChannel);
	bgmChannel->setVolume(0.3f);*/

	FMOD::Channel* ch = nullptr;
	auto it = soundChannelMap.find(bgmArray[1]);
	if (it != soundChannelMap.end()) {
		ch = it->second;
		ch->stop();
	}
	result = system->playSound(bgmArray[1], 0, false, &ch);
	ch->setVolume(0.2f);
	soundChannelMap[bgmArray[1]] = ch;
	
}

SoundManager::~SoundManager() {
	if (sound1) {
		sound1->release();
		sound1 = nullptr;
	}
	
	if (bgm) {
		bgm->release();
		bgm = nullptr;
	}

	if (combatBGM) {
		combatBGM->release();
		combatBGM = nullptr;
	}

	if (channel) {
		channel->stop();
		channel = nullptr;
	}

	if (bgmChannel) {
		bgmChannel->stop();
		bgmChannel = nullptr;
	}
	if (bgmChannel2) {
		bgmChannel2->stop();
		bgmChannel2 = nullptr;
	}

	for (auto& sfx : sfxArray)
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

	for (auto& channel : channelArray)
	{
		if(channel)
		{
			channel->stop();
			channel = nullptr;
		}
	}

	if (system) {
		system->close();
		system->release();
		system = nullptr;
	}
}

// --- Getter / Setter ---
FMOD::System* SoundManager::GetSystem() const { return system; }
void SoundManager::SetSystem(FMOD::System* sys) { system = sys; }

FMOD::Sound* SoundManager::GetSound1() const { return sound1; }
void SoundManager::SetSound1(FMOD::Sound* s) { sound1 = s; }

FMOD::Sound* SoundManager::GetBGM() const { return bgm; }
void SoundManager::SetBGM(FMOD::Sound* s) { bgm = s; }

FMOD::Channel* SoundManager::GetChannel() const { return channel; }
void SoundManager::SetChannel(FMOD::Channel* ch) { channel = ch; }

FMOD_RESULT SoundManager::GetResult() const { return result; }
void SoundManager::SetResult(FMOD_RESULT res) { result = res; }

void* SoundManager::GetExtraDriverData() const { return extraDriverData; }
void SoundManager::SetExtraDriverData(void* data) { extraDriverData = data; }


