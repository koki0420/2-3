#include "SceneTutorial.h"

#include <Windows.h>
#include <cmath>
#include <cstdio>
#include <memory>
#include <imgui.h>

#include "Graphics.h"
#include "ShapeRenderer.h"
#include "EffectManager.h"
#include "SceneLoading.h"
#include "SceneGame.h"
#include "SceneManager.h"

void SceneTutorial::Initialize()
{
	stage.model = std::make_unique<Model>("Data/Model/Stage/stage4.mdl");
	stage.position = { 0.0f,-20.0f,0.0f };
	stage.angle = { 0.0f,0.0f,0.0f };
	stage.scale = { 0.2f,0.2f,0.2f };
	stage.UpdateTransform();

	player.Initialize();

	cameraController.Reset(player.GetPosition(), player.GetAngle().y);
	cameraController.SyncControllerToCamera(camera);

	tutorialStep = TutorialStep::Move;
	movedDistance = 0.0f;
	previousPlayerPosition = player.GetPosition();
	rotatedAngle = 0.0f;
	previousCameraYaw = 0.0f;
	dodgeCount = 0;
	previousDodging = player.GetIsDodging();

	//読み込みはシーン開始時に
	tutorialEnemy = std::make_unique<Enemy>(
		DirectX::XMFLOAT3{ 0.0f,-25.0f,0.0f });
	tutorialEnemyActive = false;

	tutorialEnemyHP = tutorialEnemyMaxHP;

	enemyDeathTime = 0.0f;
	for (int i = 0;i < 3;++i)
	{
		weaponChecked[i] = false;
	}
	changeCount = 0;

}

void SceneTutorial::Finalize()
{
	player.StopMusouEffect();
	tutorialEnemy.reset();
	ClipCursor(nullptr);
	stage.model.reset();
}

void SceneTutorial::Update(float elapsedTime)
{
	stage.UpdateTransform();

	cameraController.SetFocus(player.GetPosition());
	cameraController.SetBloodAttack(false);
	cameraController.Update(elapsedTime, GetActiveWindow());
	cameraController.SyncControllerToCamera(camera);

	player.Update(elapsedTime, stage, camera);
	UpdateTutorialEnemy(elapsedTime);
	UpdateTutorial();

	EffectManager::Instance().Update(elapsedTime);

}

void SceneTutorial::UpdateTutorial()
{
	const DirectX::XMFLOAT3 position = player.GetPosition();

	const DirectX::XMFLOAT3 front = camera.GetFront();
	const float currentYaw = atan2f(front.x, front.z);

	switch (tutorialStep)
	{
	case TutorialStep::Move:
	{
		const float dx = position.x - previousPlayerPosition.x;
		const float dz = position.z - previousPlayerPosition.z;
		movedDistance += std::sqrt(dx * dx + dz * dz);

		if (movedDistance >= requiredMoveDistance)
		{
			movedDistance = requiredMoveDistance;

			//camera
			rotatedAngle = 0.0f;
			previousCameraYaw = currentYaw;

			tutorialStep = TutorialStep::Camera;
		}
		break;
	}
	case TutorialStep::Camera:
	{
		const float difference =
			DirectX::XMScalarModAngle(
				currentYaw - previousCameraYaw);

		rotatedAngle += fabsf(difference);
		previousCameraYaw = currentYaw;

		if (rotatedAngle >= requiredCameraAngle)
		{
			rotatedAngle = requiredCameraAngle;

			//dodge
			dodgeCount = 0;
			previousDodging = player.GetIsDodging();

			tutorialStep = TutorialStep::Dodge;
		}

		break;
	}
	case TutorialStep::Dodge:
	{
		const bool dodging = player.GetIsDodging();

		if (dodging && !previousDodging)
		{
			++dodgeCount;
		}

		previousDodging = dodging;

		if (dodgeCount >= requiredDodgeCount)
		{
			SpawnTutorialEnemy();
			tutorialStep = TutorialStep::Attack;
		}

		break;
	}
	case TutorialStep::Attack:
	{
		if (!tutorialEnemy || !tutorialEnemyActive ||
			tutorialEnemyHP <= 0.0f)break;

		if (player.GetBlood())break;

		DirectX::XMFLOAT3 enemyPosition = tutorialEnemy->GetPos();
		enemyPosition.y += enemyHitHeight;

		if (player.CheckAttackHit(0, enemyPosition, enemyRadius))
		{
			tutorialEnemyHP -= player.GetPAtkDmg();

			if (tutorialEnemyHP <= 0.0f)
			{
				tutorialEnemyHP = 0.0f;
				tutorialEnemy->GetEnemyAnimation()->PlayAnimation("Death", false);
			}
		}

		break;
	}
	case TutorialStep::WeaponChange:
	{
		const int index = player.GetWeaponNum();

		if (index < 0 || index >= 3)break;

		if (!weaponChecked[index])
		{
			weaponChecked[index] = true;
			++changeCount;
		}
		if (changeCount >= 3)
		{

			SpawnTutorialEnemy();

			player.AddBlood(100.0f);

			tutorialStep = TutorialStep::BloodAttack;
		}


		break;
	}
	case TutorialStep::BloodAttack:
	{
		if (!tutorialEnemy || !tutorialEnemyActive ||
			tutorialEnemyHP <= 0.0f)break;

		if (!player.GetBlood())break;

		DirectX::XMFLOAT3 enemyPosition = tutorialEnemy->GetPos();
		enemyPosition.y += enemyHitHeight;

		if (player.CheckAttackHit(0, enemyPosition, enemyRadius))
		{
			tutorialEnemyHP -= player.GetPAtkDmg();

			if (tutorialEnemyHP <= 0.0f)
			{
				tutorialEnemyHP = 0.0f;
				tutorialEnemy->GetEnemyAnimation()->PlayAnimation("Death", false);
			}
		}
		break;
	}
	case TutorialStep::Musou:
	{
		if (player.GetIsMusou())
		{
			tutorialStep = TutorialStep::Finish;
		}
		else if (player.GetGauge() <= (BLOOD_GAUGE_MAX * 0.9f))
		{
			player.AddBlood(BLOOD_GAUGE_MAX);
		}

		break;
	}
	case TutorialStep::Finish:
	{
		if (GetAsyncKeyState(VK_RETURN) & 0x80000)
		{
			SceneManager::Instance().ChangeScene(
				new SceneLoading(new SceneGame));
			return;
		}
		break;
	}

	break;
	}


	previousPlayerPosition = position;
}

void SceneTutorial::SpawnTutorialEnemy()
{
	DirectX::XMFLOAT3 position = player.GetPosition();
	const float yaw = player.GetAngle().y;

	//playerの前に配置
	position.x += std::sin(yaw) * 100.0f;
	position.z += std::cos(yaw) * 100.0f;
	position.y = -25.0f;

	//ステージの外に出ないように
	if (position.x < -230.0f)position.x = -230.0f;
	if (position.x > 230.0f)position.x = 230.0f;
	if (position.z < -230.0f)position.z = -230.0f;
	if (position.z > 230.0f)position.z = 230.0f;

	tutorialEnemy->SetPos(position);
	tutorialEnemyHP = tutorialEnemyMaxHP;
	enemyDeathTime = 0.0f;

	tutorialEnemy->SetDisPlay(true);
	tutorialEnemy->TargetPos(player.GetPosition());

	tutorialEnemy->GetEnemyAnimation()->PlayAnimation("Idle", true);

	tutorialEnemy->Update(0.0f);
	tutorialEnemyActive = true;

}

void SceneTutorial::UpdateTutorialEnemy(float elapsedTime)
{
	if (!tutorialEnemy||!tutorialEnemyActive)return;
		

	if(tutorialEnemyHP > 0.0f)
	{
		tutorialEnemy->TargetPos(player.GetPosition());
		tutorialEnemy->Update(elapsedTime);
	}
	else
	{
		Animation* enemyAnimation = tutorialEnemy->GetEnemyAnimation();
		enemyAnimation->Update(elapsedTime);
		enemyDeathTime += elapsedTime;
		if (enemyDeathTime >= enemyDeathDuretion)
		{
			tutorialEnemyActive = false;
			if (tutorialStep == TutorialStep::Attack)
			{
				tutorialStep = TutorialStep::WeaponChange;
			}
			else if (tutorialStep == TutorialStep::BloodAttack)
			{
				player.AddBlood(BLOOD_GAUGE_MAX);
				tutorialStep = TutorialStep::Musou;
			}
			
		}
	}

}

void SceneTutorial::Render(float elapsedTime)
{
	ID3D11DeviceContext* dc = Graphics::Instance().GetDeviceContext();
	ModelRenderer* modelRenderer = Graphics::Instance().GetModelRenderer();

	RenderContext rc{};
	rc.deviceContext = dc;
	rc.renderState = Graphics::Instance().GetRenderState();
	rc.camera = &camera;
	rc.high_light = true;
	rc.rimEnabled = 0.0f;
	rc.rimColor = { 0.0f,0.0f,0.0f,1.0f };

	rc.highlightColor = { 0.1f,0.05f,0.0f,1.0f };
	modelRenderer->Render(rc, stage.transform, stage.model.get(), ShaderId::Lambert);

	rc.highlightColor = { 0.2f,0.2f,0.2f,1.0f };
	player.Render(elapsedTime, rc);

	if (tutorialEnemy&&tutorialEnemyActive)
	{
		rc.highlightColor = { 0.1f,0.1,0.2,1.0f };
		tutorialEnemy->Render(rc, modelRenderer);
	}

	Graphics::Instance().GetShapeRenderer()->Render(dc, camera.GetView(), camera.GetProjection());

	EffectManager::Instance().Render(camera.GetView(), camera.GetProjection());
	player.UIRender(elapsedTime, dc);
	RenderTutorialUI();


}

void SceneTutorial::RenderTutorialUI()
{
	// 操作を奪わない画面表示。DrawGUIがDebug限定でも説明を表示する。
	// 日本語フォントの設定を要求しないよう、表示文はひとまず英語にする。
	ImDrawList* drawList = ImGui::GetForegroundDrawList();
	// フルスクリーン・ウィンドウ共通で、現在の描画領域を基準にする。
	const ImGuiViewport* viewport = ImGui::GetMainViewport();
	const float screenWidth = viewport->Size.x;
	const float screenHeight = viewport->Size.y;
	const float panelWidth = screenWidth > 540.0f ? 500.0f : screenWidth - 40.0f;

	// 横中央、画面上端から高さの10％の位置。
	const float left = viewport->Pos.x + (screenWidth - panelWidth) * 0.5f;
	const float top = viewport->Pos.y + screenHeight * 0.1f;

	drawList->AddRectFilled(
		ImVec2(left, top), ImVec2(left + panelWidth, top + 110.0f),
		IM_COL32(0, 0, 0, 200), 8.0f);

	drawList->AddText(ImVec2(left + 16.0f, top + 14.0f),
		IM_COL32(255, 220, 100, 255), "TUTORIAL");

	switch (tutorialStep)
	{
	case TutorialStep::Move:
	{
		drawList->AddText(ImVec2(left + 16.0f, top + 42.0f),
			IM_COL32(255, 255, 255, 255), "Use WASD to move. Mouse: look around.");

		char progress[96]{};
		std::snprintf(progress, sizeof(progress), "Distance: %.1f / %.1f",
			movedDistance, requiredMoveDistance);
		drawList->AddText(ImVec2(left + 16.0f, top + 70.0f),
			IM_COL32(255, 255, 255, 255), progress);
		break;
	}
	case TutorialStep::Camera:
	{
		drawList->AddText(
			ImVec2(left + 16.0f, top + 42.0f),
			IM_COL32(255, 255, 255, 255),
			"Move the mouse to look around.");

		char progress[96]{};
		std::snprintf(
			progress, sizeof(progress),
			"Rotation: %.1f / %.1f degrees",
			DirectX::XMConvertToDegrees(rotatedAngle),
			DirectX::XMConvertToDegrees(requiredCameraAngle));

		drawList->AddText(
			ImVec2(left + 16.0f, top + 70.0f),
			IM_COL32(255, 255, 255, 255),
			progress);

		break;
	}
	case TutorialStep::Dodge:
	{
		drawList->AddText(
			ImVec2(left + 16.0f, top + 42.0f),
			IM_COL32(255, 255, 255, 255),
			"Press Space to dodge 3 times.");

		char progress[64]{};
		std::snprintf(
			progress, sizeof(progress),
			"Dodge: %d / %d",
			dodgeCount, requiredDodgeCount);

		drawList->AddText(
			ImVec2(left + 16.0f, top + 70.0f),
			IM_COL32(255, 255, 255, 255),
			progress);

		break;
	}
	case TutorialStep::Attack:
	{
		drawList->AddText(
			ImVec2(left + 16.0f, top + 42.0f),
			IM_COL32(255, 255, 255, 255),
			"Defeat the enemy with normal attacks (right click).");

		char progress[96]{};
		std::snprintf(progress, sizeof(progress), "Enemy HP: %.0f / %.0f",
			tutorialEnemyHP, tutorialEnemyMaxHP);
		drawList->AddText(
			ImVec2(left + 16.0f, top + 70.0f),
			IM_COL32(255, 255, 255, 255), progress);
		break;
	}
	case TutorialStep::WeaponChange:
	{
		drawList->AddText(
			ImVec2(left + 16.0f, top + 42.0f),
			IM_COL32(255, 255, 255, 255),
			"Use 1, 2, 3 to equip all three weapons.");

		char progress[64]{};
		std::snprintf(
			progress, sizeof(progress),
			"Weapons: %d / 3", changeCount);

		drawList->AddText(
			ImVec2(left + 16.0f, top + 70.0f),
			IM_COL32(255, 255, 255, 255),
			progress);

		break;
	}
	case TutorialStep::BloodAttack:
	{
		drawList->AddText(
			ImVec2(left + 16.0f, top + 42.0f),
			IM_COL32(255, 255, 255, 255),
			"Defeat the enemy with blood attacks (left click).");

		char progress[96]{};
		std::snprintf(
			progress, sizeof(progress),
			"Enemy HP: %.0f / %.0f",
			tutorialEnemyHP, tutorialEnemyMaxHP);

		drawList->AddText(
			ImVec2(left + 16.0f, top + 70.0f),
			IM_COL32(255, 255, 255, 255),
			progress);

		break;
	}
	case TutorialStep::Musou:
	{
		drawList->AddText(
			ImVec2(left + 16.0f, top + 42.0f),
			IM_COL32(255, 255, 255, 255),
			"Press R to enter Musou mode.");

		drawList->AddText(
			ImVec2(left + 16.0f, top + 70.0f),
			IM_COL32(255, 255, 255, 255),
			"Use the weapon with the filled blood gauge.");

		break;
	}
	case TutorialStep::Finish:
		drawList->AddText(ImVec2(left + 16.0f, top + 42.0f),
			IM_COL32(130, 255, 150, 255), "Practice complete!");
		drawList->AddText(ImVec2(left + 16.0f, top + 70.0f),
			IM_COL32(255, 255, 255, 255), "You can continue exploring this practice stage.");
		break;
	}
}

void SceneTutorial::DrawGUI()
{
#ifdef _DEBUG
	if (ImGui::Begin("Tutorial debug"))
	{
		ImGui::Text("Moved distance:%.1f", movedDistance);
		if (ImGui::Button("Restart move step"))
		{
			tutorialStep = TutorialStep::Move;
			movedDistance = 0.0f;
			previousPlayerPosition = player.GetPosition();
			rotatedAngle = 0.0f;
			previousCameraYaw = 0.0f;
			dodgeCount = 0;
			previousDodging = player.GetIsDodging();
			tutorialEnemyActive = false;
			tutorialEnemyHP = tutorialEnemyMaxHP;
			enemyDeathTime = 0.0f;
			for (int i = 0; i < 3; ++i)
			{
				weaponChecked[i] = false;
			}
			changeCount = 0;
		}

		const float degrees =
			DirectX::XMConvertToDegrees(rotatedAngle);
		ImGui::Text("Camera rotation: %.1f degrees", degrees);

	}
	ImGui::End();
#endif // DEBUG

}