#pragma once

#include"Framework.h"
#include "SceneTitle.h"
#include "SceneGame.h"
#include "Graphics.h"
#include"Sprite.h"
#include <SceneManager.h>
#include<SceneLoading.h>
#include "SceneTutorial.h"



SceneTitle::SceneTitle()
{
	
}

SceneTitle::~SceneTitle()
{

}
void SceneTitle::Initialize()
{
	
	spriteGame = std::make_unique<Sprite>(Graphics::Instance().GetDevice(), "Data/Sprite/ic_input_capsule_start_128.png");
	sprite = std::make_unique<Sprite>(Graphics::Instance().GetDevice(), "Data/Sprite/ic_input_key-wide-filled_exit_128.png");
	Tutorial = std::make_unique<Sprite>(Graphics::Instance().GetDevice(), "Data/Sprite/Tutorial.png");
	title= std::make_unique<Sprite>(Graphics::Instance().GetDevice(), "Data/Sprite/title.png");
	Click = std::make_unique< audio_source_voice>(AudioResource::audio_buffers[0]);
}
void SceneTitle::Finalize()
{
	Click->stop();
}
void SceneTitle::Update(float elapsedTime)
{
	while (ShowCursor(TRUE) <= 0) {}
	POINT mousePos;
	GetCursorPos(&mousePos); // 画面全体の座標（スクリーン座標）

	// ゲームウィンドウ内の座標に変換
	ScreenToClient(Graphics::Instance().GetWindowHandle(), &mousePos);
	// mousePos.x, mousePos.y がウィンドウ内のマウス座標
	int mx = mousePos.x;
	int my = mousePos.y;

	float S_W = Graphics::Instance().GetScreenWidth();
	float S_H = Graphics::Instance().GetScreenHeight();

	S_W / 10, S_H / 1.7f;

	float spriteWidth = 256 * S_W / 1920;
	float spriteHeight = 256 * S_H / 1080;

	// レンダリングと同じ値を使う
	const float gameX =
		S_W - spriteWidth - 1300.0f * S_W / 1920.0f;

	const float exitX =
		S_W - spriteWidth - 450.0f * S_W / 1920.0f;

	const float tutorialX =
		S_W - spriteWidth - 850.0f * S_W / 1920.0f;

	const float posY =
		S_H - spriteHeight - 90.0f;

	
		
	//左クリックの押下情報を記録
	static bool prev = false;
	bool now = (GetAsyncKeyState(VK_LBUTTON) & 0x8000);


	if ((my >= posY && my <= posY + spriteHeight) && !now)
	{
		// Game
		if (mx >= gameX && mx <= gameX + spriteWidth && prev)
		{
			Click->play();SceneManager::Instance().ChangeScene(new SceneLoading(new SceneGame));
		}

		// Exit
		if (mx >= exitX && mx <= exitX + spriteWidth && prev)
		{
			Click->play();
			PostMessage(Graphics::Instance().GetWindowHandle(),WM_CLOSE,0,0);
		}

		// Tutorial
		if (mx >= tutorialX && mx <= tutorialX + spriteWidth && prev)
		{
			Click->play();SceneManager::Instance().ChangeScene(new SceneLoading(new SceneTutorial));
		}
	}
	
	prev = now;
}
void SceneTitle::Render(float elapsedTime)
{
	ID3D11DeviceContext* dc = Graphics::Instance().GetDeviceContext();
	RenderState* renderState = Graphics::Instance().GetRenderState();
	ModelRenderer* modelRenderer = Graphics::Instance().GetModelRenderer();

	RenderContext rc;
	rc.deviceContext = dc;
	rc.renderState = renderState;

	// レンダーステート設定
	dc->OMSetDepthStencilState(rc.renderState->GetDepthStencilState(DepthState::TestAndWrite), 0);
	// ブレンドステート設定
	dc->OMSetBlendState(rc.renderState->GetBlendState(BlendState::Transparency), nullptr, 0xFFFFFFFF);
	
	float screenWidth = static_cast<float>(Graphics::Instance().GetScreenWidth());
	float screenHeight = static_cast<float>(Graphics::Instance().GetScreenHeight());
	// 2Dスプライト描画
	{
		float spriteWidth = 1920 * screenWidth / 1920;
		float spriteHeight = 1080 * screenHeight / 1080;
		title->Render(dc, 0, 0, 0, spriteWidth, spriteHeight, 0, 1, 1, 1, 1);
	}

	{
		float spriteWidth = 256 * screenWidth / 1920;
		float spriteHeight = 256 * screenHeight / 1080;
		float positionX = screenWidth - spriteWidth ;
		float positionY = screenHeight - spriteHeight ;

		float gameX =screenWidth - spriteWidth - 1250.0f * screenWidth / 1920.0f;

		float exitX =screenWidth - spriteWidth - 450.0f * screenWidth / 1920.0f;

		float tutorialX =screenWidth - spriteWidth - 850.0f * screenWidth / 1920.0f;

		float posY = screenHeight - spriteHeight - 90.0f;

		spriteGame->Render(dc,gameX,posY,0,spriteWidth,spriteHeight,0,1,1,1,1);

		sprite->Render(dc,exitX,posY,0,spriteWidth,spriteHeight,0,1,1,1,1);

		Tutorial->Render(dc,tutorialX,posY,0,spriteWidth,spriteHeight,0,1,1,1,1);
	
	}	
}



