#pragma once 
#include <Sprite.h>
#include <memory>
#include <audio.h>

class ScenePause
{
private:
	ScenePause() {};
	~ScenePause() {};

public:

	static ScenePause& Instance()
	{
		static ScenePause instance;
		return instance;
	}

	void Initialize();

	void SetPaues(bool P) { pause = P; }

	bool GetPause() { return pause; }

	void Update(float elapsedTime);

	void Render();
private:
	std::unique_ptr<Sprite> Title;
	std::unique_ptr<Sprite> Exit;
	std::unique_ptr<Sprite> Alpha;
	std::unique_ptr<Sprite> Pause;

	std::unique_ptr<audio_source_voice> Click = nullptr;

	bool pause = false;
};