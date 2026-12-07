#pragma once

#include "Scene.h"
#include "Object.h"
#include "Camera.h"
#include "CameraController.h"
#include "Player.h"
#include "Enemy.h"
#include <memory>

class SceneTutorial :public Scene
{
public:
	void Initialize()override;
	void Finalize()override;
	void Update(float elapsedTime)override;
	void Render(float elapsedTime)override;
	void DrawGUI()override;

	const Camera* GetCamera()const override
	{
		return &camera;
	}

private:
	enum class TutorialStep
	{
		Move,
		Camera,
		Dodge,
		Attack,
		WeaponChange,
		BloodAttack,
		Musou,

		Finish
	};

	void UpdateTutorial();
	void RenderTutorialUI();

	void SpawnTutorialEnemy();
	void UpdateTutorialEnemy(float elapsedTime);

	Camera camera;
	CameraController cameraController;
	Object stage;
	Player player;

	TutorialStep tutorialStep = TutorialStep::Move;

	//シーン開始時にEnemyを用意
	bool tutorialEnemyActive = false;

	//move
	DirectX::XMFLOAT3 previousPlayerPosition = { 0,0,0 };
	float movedDistance = 0.0f;
	float requiredMoveDistance = 100.0f;//この距離動くとMoveチュートリアルが終わる

	//camera
	float previousCameraYaw = 0.0f;//前回の左右角度
	float rotatedAngle = 0.0f;//回した合計
	float requiredCameraAngle = DirectX::XM_2PI;//360度

	//dodge
	int dodgeCount = 0;
	int requiredDodgeCount = 3;
	bool previousDodging = false;

	//attack
		//enemy
	std::unique_ptr<Enemy>tutorialEnemy;
	float tutorialEnemyMaxHP = 50.0f;
	float tutorialEnemyHP = 50.0f;
	float enemyRadius = 8.0f;
	float enemyHitHeight = 10.0f;
	float enemyDeathTime = 0.0f;
	float enemyDeathDuretion = 2.0f;//死亡演出

	//weaponChange
	bool weaponChecked[3] = { false,false,false };
	int changeCount = 0;

	//bloodAttack


	//musou

};