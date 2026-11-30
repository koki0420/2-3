#include "SceneManager.h"
#include "ScenePause.h"
#include <Windows.h>

void SceneManager::Update(float elapsedTime)
{
	if (nextScene)
	{
		//古いシーンを終了処理
		Clear();

		//新しいシーンを設定
		currentScene = nextScene;
		nextScene = nullptr;

		//シーン初期化処理
		if (!currentScene->IsReady())
		{
			ScenePause::Instance().Initialize();
			currentScene->Initialize();
		}
	}
	if (ScenePause::Instance().GetPause())ScenePause::Instance().Update(elapsedTime);
	
	else if (currentScene)
	{
		currentScene->Update(elapsedTime);
	}
	if (GetAsyncKeyState(VK_ESCAPE) & 0x0001)ScenePause::Instance().SetPaues(true);
	
}

void SceneManager::Render(float elapsedTime)
{
	if (currentScene)
		currentScene->Render(elapsedTime);
	if (ScenePause::Instance().GetPause())
	{
		ScenePause::Instance().Render();
	}
}

void SceneManager::DrawGUI()
{
	if (currentScene)
		currentScene->DrawGUI();
}

//シーンクリア
void SceneManager::Clear()
{
	if (currentScene)
	{
		currentScene->Finalize();
		delete currentScene;
		currentScene = nullptr;
	}
}

//シーン切り替え
void SceneManager::ChangeScene(Scene* scene)
{
	//新しいシーンを設定
	nextScene = scene;
}

const Camera* SceneManager::GetCamera() const
{
	return currentScene ? currentScene->GetCamera() : nullptr;
}