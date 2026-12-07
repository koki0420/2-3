#pragma once

#include "Scene.h"
#include "Graphics.h"
#include<Sprite.h>
#include"audio.h"
#include"AudioResource.h"
class SceneTitle :public Scene
{
public:
	SceneTitle() ;
	~SceneTitle();

public:
	void Initialize()override;
	void Finalize()override;

	void Update(float elapsedTime)override;
	void Render(float elapsedTime)override;

private:

	std::unique_ptr<Sprite> spriteGame = nullptr;
	std::unique_ptr<Sprite> sprite = nullptr;
	std::unique_ptr<Sprite> title = nullptr;
	std:: unique_ptr<Sprite> Tutorial = nullptr;
	std::unique_ptr<audio_source_voice> Click = nullptr;

};
