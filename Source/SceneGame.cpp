#pragma once

#include "SceneGame.h"
#include <imgui.h>
#include <ImGuizmo.h>
#include <DirectXCollision.h>
#include <algorithm>

#include "Graphics.h"
#include "Collision.h"
#include <SceneManager.h>
#include"SceneTitle.h"
#include"SceneResult.h"
#include"SceneLoading.h"

#include <EffectManager.h>

#include "audio.h"
#include "AudioResource.h"
#include <ScenePause.h>

#define BOSS_MAX 5000


SceneGame::SceneGame()
{
	
}

SceneGame::~SceneGame()
{

	

}

void SceneGame::Initialize()
{

	stage.model = std::make_unique<Model>("Data/Model/Stage/stage4.mdl");

	enemy_num = 0;

	stage.scale.x = 0.2f;
	stage.scale.y = 0.2f;
	stage.scale.z = 0.2f;

	stage.position.y = -20;

	boss.BOSS = std::make_unique<Boss>(DirectX::XMFLOAT3{ 0, 0, 0 });
	boss.hp = BOSS_MAX;

	cameraController.SyncCameraToController(camera);

	DirectX::XMFLOAT3 position;
	for (int i = 0;i < 16;i += 1)
	{
		for (int j = 0;j < 16;j += 1)
		{
			position = { -260.0f + (520.0f / 15.0f) * i,-25,-260.0f + (520.0f / 15.0f) * j };
			auto enemy = std::make_unique<Enemy>(position);

			enemies.push_back({ enemy.get(), enemyMaxHP });
			EnemyManager::Instance().Register(std::move(enemy));
			++enemy_num;
		}
	}

	if (boss.BOSS->Clear())
	{
		SceneManager::Instance().ChangeScene(new SceneLoading(new SceneResult(player.GetHitCount())));
	}

	player.Initialize();

	cameraController.Reset(player.GetPosition(), player.GetAngle().y);

	cameraController.SyncControllerToCamera(camera);

	SpriteOVER = std::make_unique<Sprite>(Graphics::Instance().GetDevice(), "Data/Sprite/gameover_transparent.png");//
	SpriteCLEAR = std::make_unique<Sprite>(Graphics::Instance().GetDevice(), "Data/Sprite/gameclear_smooth_transparent.png");//
	spriteHP = std::make_unique<Sprite>(Graphics::Instance().GetDevice(), "Data/Sprite/gauge_bar_blue-gold_01_ff4444_128.png");//
	spriteCOUNT = std::make_unique<Sprite>(Graphics::Instance().GetDevice(), "Data/Sprite/hitcount.png");
	spritekey = std::make_unique<Sprite>(Graphics::Instance().GetDevice(), "Data/Sprite/button.png");
	sprite = std::make_unique<Sprite>(Graphics::Instance().GetDevice(), "Data/Sprite/motion.png");
	spritemouse = std::make_unique<Sprite>(Graphics::Instance().GetDevice(), "Data/Sprite/Click.png");

	EnemyManager::Instance().Target(player.GetPosition());

	HitEffect = EffectManager::Instance().CreateEffect("Data/Effect/Hit.efkefc");
	GetBlad_Effect = EffectManager::Instance().CreateEffect("Data/Effect/Blad.efkefc");


	DirectX::XMStoreFloat4x4(
		&previousViewProjection,
		DirectX::XMLoadFloat4x4(&camera.GetView()) *
		DirectX::XMLoadFloat4x4(&camera.GetProjection()));

	hasPreviousViewProjection = false;

	ScenePause::Instance().SetPaues(false);

	Damage = false;

	BGM		= std::make_unique< audio_source_voice>(AudioResource::audio_buffers[1]);
	BOSSBGM	= std::make_unique< audio_source_voice>(AudioResource::audio_buffers[2]);
	Pause	= std::make_unique< audio_source_voice>(AudioResource::audio_buffers[3]);
	GameoverSound = std::make_unique< audio_source_voice>(AudioResource::audio_buffers[10]);
	GameclreaSound= std::make_unique< audio_source_voice>(AudioResource::audio_buffers[11]);
	BGM->volume(0.8);
	BOSSBGM->volume(0.6);
	BGM->play(XAUDIO2_LOOP_INFINITE);
}	

void SceneGame::Finalize()
{
	enemies.clear();
	EnemyManager::Instance().Clear();

}

void SceneGame::Update(float elapsedTime)
{
	enemy_timer += elapsedTime;
	//�G
	{
		if (enemy_timer >= 1)
		{
			enemy_timer = 0;
			EnemyManager::Instance().Enemy_display(player.GetPosition());
		}
		EnemyManager::Instance().Target(player.GetPosition());
		EnemyManager::Instance().Update(elapsedTime);
	}
	//�X�e�[�W
	stage.UpdateTransform();

	//�J����
	{
		cameraController.SetFocus(player.GetPosition());
		cameraController.SetBloodAttack(false);
		cameraController.Update(elapsedTime, GetActiveWindow());
		cameraController.SyncControllerToCamera(camera);
	}
	player.Update(elapsedTime, stage, camera);

	//�{�X
	if(boss.BOSS->Boss_Alive())
	{
		boss.BOSS->TargetPos(player.GetPosition());
		boss.BOSS->Update(elapsedTime);
	}

	if (Boss_Dead)
	{
		boss.BOSS->Boss_Dead(Boss_Dead);
		
		if (!(boss.BOSS->Boss_Alive()))
		{
			
			boss.BOSS->Boss_Chage();
			boss.hp = BOSS_MAX;
			Boss_Dead = false;
			
		}
		
	}
	else
	{
		
		if (enemy_num <= 0)
		{
			Respawn();
			boss.BOSS->Boss_Set(true);
			if (boss.BOSS->GET_boss_count() == 2)
			{
				BGM->stop();
				BOSSBGM->play(XAUDIO2_LOOP_INFINITE);
			}
		}
		
	}

	EffectPlayer = player.GetPosition();
	//�G�̏���
	{
		
		
		enemy_num = 0;
		for (size_t i = 0;i < enemies.size();++i)
		{
			auto& target = enemies[i];
			//���t�Q�b�g�I�I
			for (int i = 0;i < 3;i += 1)
			{
				if (target.enemy->GetBlood(i))
				{
					player.AddRandomBlood();
					target.enemy->SetBlood(i, false);

					//�Q�b�g�G�t�F�N�g
					EffectManager::Instance().PlayEffect(GetBlad_Effect, 
						{EffectPlayer.x,EffectPlayer.y+5.0f,EffectPlayer.z}, player.GetAngle(), 10.0f);

				}
				
			}
			//�G�ւ̃_���[�W
			if (!target.enemy->Alive())
			{
				continue;
			}
			if (player.CheckAttackHit(i, GetEnemyHitCenter(*target.enemy),
				enemyHitRadius))
			{
				target.enemy->SetKnockBack(true,player.GetIsMusou());
				target.hp -= player.GetPAtkDmg();
				cameraController.SetBloodAttack(player.GetBlood());
				DirectX::XMFLOAT3 epos = target.enemy->GetPos();
				HitEffect->Play({ epos.x,epos.y + 10.0f,epos.z }, 10.0f);
				if (target.hp <= 0.0f)
				{
					DefeatEnemy(i);
				}
			}

			//�G����̍U��

			if (target.enemy->GetEnemyAnimation()->IsPlaying("Punch")
				&& target.enemy->GetEnemyAnimation()->GetCurrentFrame() >= 24 &&
				target.enemy->GetEnemyAnimation()->GetCurrentFrame() <= 48)
			{
				player.CheckTakeAttack(target.enemy->GetPos(), 20.0f,10.0f);
			}

			if (EnemyManager::Instance().Enemy_Alive(i))
			{
				enemy_num += 1;
			}
		}
	}

	//�{�X�̏���
	{
		//�{�X�ւ̃_���[�W
		if (boss.BOSS->Boss_Alive()&&boss.BOSS->Get_Middle_Jump())
		{
			if (player.CheckAttackHit(0, boss.BOSS->GetPos(),
				40.0f))
			{
				boss.hp -= player.GetPAtkDmg();
				HitEffect->Play(boss.BOSS->GetPos(), 1.0f);
				cameraController.SetBloodAttack(player.GetBlood());

				if (boss.hp <= 0.0f)
				{
					Boss_Dead = true;
				}
			}
			if (boss.hp <= 0.0f)
			{
				Boss_Dead = true;
			}
			//�G����̍U��
			if (boss.BOSS->GetMiddleAnimation()->IsPlaying("Jump")
				&& boss.BOSS->GetMiddleAnimation()->GetCurrentFrame() >= 70 &&
				boss.BOSS->GetMiddleAnimation()->GetCurrentFrame() <= 90)
			{
				player.CheckTakeAttack(boss.BOSS->GetPos(), 70.0f,5.0f);
			}

			//�G����̍U��
			if (boss.BOSS->GetBossAnimation()->IsPlaying("Attack")
				&& boss.BOSS->GetBossAnimation()->GetCurrentFrame() >= 36 &&
				boss.BOSS->GetBossAnimation()->GetCurrentFrame() <= 45)
			{
				player.CheckTakeAttack(boss.BOSS->GetPos(), 100.0f,10.0f);
			}

			//�G����̍U��
			if (boss.BOSS->GetBossAnimation()->IsPlaying("Jump_Attack")
				&& boss.BOSS->GetBossAnimation()->GetCurrentFrame() >= 48 &&
				boss.BOSS->GetBossAnimation()->GetCurrentFrame() <= 70)
			{
				player.CheckTakeAttack(boss.BOSS->GetPos(), 100.0f,15.0f);
			}

		}
	}
	EffectManager::Instance().Update(elapsedTime);

	if (boss.BOSS->Clear())
	{
		if (clearTimer > 2)
		{
			SceneManager::Instance().ChangeScene(new SceneResult(player.GetHitCount()));
		}
		else
		{
			BOSSBGM->stop();
			GameclreaSound->play();
		}
		clearTimer += elapsedTime;
	}
	if (player.GetPlayerHP()<=0)
	{
		if(clearTimer>3)
		{
			SceneManager::Instance().ChangeScene(new SceneResult(player.GetHitCount()));
		}
		else GameoverSound->play();
		clearTimer += elapsedTime;
	}

	{
		static int pause_time = 0;
		pause_time += 1;
		if (GetAsyncKeyState(VK_ESCAPE) & 0x0001)
		{
			Pause->play();
			if (pause_time >= 10)ScenePause::Instance().SetPaues(true);
			if (ScenePause::Instance().GetPause())pause_time = 0;
		}
	}

	
}

void SceneGame::Render(float elapsedTime)
{
	DirectX::XMFLOAT4X4 currentViewProjection{};

	DirectX::XMStoreFloat4x4(&currentViewProjection,
		DirectX::XMLoadFloat4x4(&camera.GetView()) *
		DirectX::XMLoadFloat4x4(&camera.GetProjection()));



	ID3D11DeviceContext* dc = Graphics::Instance().GetDeviceContext();
	RenderState* renderState = Graphics::Instance().GetRenderState();
	ModelRenderer* modelRenderer = Graphics::Instance().GetModelRenderer();

	ShapeRenderer* shapeRenderer = Graphics::Instance().GetShapeRenderer();

	RenderContext rc;
	rc.deviceContext = dc;

	rc.renderState = renderState;
	rc.camera = &camera;

	DirectX::XMFLOAT4X4 vp;

	DirectX::XMStoreFloat4x4(&vp,
		DirectX::XMLoadFloat4x4(&camera.GetView()) *
		DirectX::XMLoadFloat4x4(&camera.GetProjection()));

	rc.high_light = true;

	rc.highlightColor = { 0.1, 0.05f, 0.0, 1 };
	modelRenderer->Render(rc, stage.transform, stage.model.get(), ShaderId::Lambert);

	rc.highlightColor = { 0.1, 0.1, 0.2, 1 };
	EnemyManager::Instance().Render(rc, modelRenderer);

	
	//���[�V�����u���[�p
	//�v���C���[�J���[�`��
	MotionBlur::Instance().BeginPlayerColorPass(dc);

	player.RenderColorPass(rc);

	//���x�o�b�t�@
	MotionBlur::Instance().BeginVelocityPass(dc);

	player.RenderVelocityPass(rc, previousViewProjection);

	// ���̃t���[���Ŕ�r�ł���悤�A���݂̍��i��ۑ�
	modelRenderer->SavePreviousBoneTransforms(
		player.GetTransform(),player.GetModel());

	MotionBlur::Instance().Execute(dc,elapsedTime);

	MotionBlur::Instance().Composite(dc,Graphics::Instance()
		.GetRenderTargetView(),Graphics::Instance().GetViewport());

	//�[�x�o�b�t�@�C��
	Graphics::Instance().SetRenderTargets();

	// �O�t���[���̃{�[���s����X�V
	if (!hasPreviousViewProjection)
	{
		previousViewProjection = currentViewProjection;

		// ����̃{�[��������������
		modelRenderer->SavePreviousBoneTransforms(
			player.GetTransform(),
			player.GetModel());

		hasPreviousViewProjection = true;
	}

	dc->OMSetBlendState(
		renderState->GetBlendState(BlendState::Opaque),
		nullptr,
		0xFFFFFFFF);

	dc->OMSetDepthStencilState(
		renderState->GetDepthStencilState(DepthState::TestAndWrite),
		0);


	


	// �ʏ펞
	rc.highlightColor = { 0.2f, 0.2f, 0.2f, 1.0f };
	rc.rimColor = { 0.0f, 0.0f, 0.0f, 1.0f };
	rc.rimEnabled = 0.0f;



	//�����
	if (player.GetIsMusou())
	{
		rc.rimEnabled = 1.0f;

		rc.rimColor =
		{
			1.0f,
			0.0f,
			0.0f,
			1.0f
		};

		rc.highlightColor = { 1.0f, 1.0f, 1.0f, 0.25f };

	}
	else
	{
		rc.rimEnabled = 0.0f;

		rc.rimScroll =
		{
			0.0f,
			0.0f
		};
	}

	player.Render(elapsedTime, rc);

	rc.rimColor ={0.0f,0.0f,0.0f,1.0f};
	rc.highlightColor = { 0.5, 0.0, 0.5, 1 };
	boss.BOSS->Render(rc, modelRenderer);


	shapeRenderer->Render(
		rc.deviceContext,
		rc.camera->GetView(),
		rc.camera->GetProjection()
	);

	EffectManager::Instance().Render(rc.camera->GetView(), rc.camera->GetProjection());

	if (showEnemyHitBoxes)
	{
		for (const auto& target : enemies)
		{
			if (!target.enemy->Alive()) continue;
			shapeRenderer->DrawSphere(
				GetEnemyHitCenter(*target.enemy), enemyHitRadius, { 0, 1, 0, 1 });
		}
	}

	{
		float screenWidth = static_cast<float>(Graphics::Instance().GetScreenWidth()) / 1280;
		float screenHeight = static_cast<float>(Graphics::Instance().GetScreenHeight()) / 720;
		
		
		spritekey->Render(dc, 1180 * screenWidth, 505 * screenHeight, 0, 45 * screenWidth, 30 * screenHeight,0,0,100,60, 0, 1, 1, 1, 1);
		sprite->Render(dc,1240 * screenWidth, 500 * screenHeight, 0, 60 * screenWidth, 40 * screenHeight,0,0,101,30, 0, 1, 1, 1, 1);

		spritemouse->Render(dc, 1200 * screenWidth, 405 * screenHeight, 0, 24 * screenWidth, 32 * screenHeight, 0, 135, 67, 105, 0, 1, 1, 1, 1);
		sprite->Render(dc, 1240 * screenWidth, 400 * screenHeight, 0, 60 * screenWidth, 40 * screenHeight,0,60 ,101,30, 0, 1, 1, 1, 1);
		spritemouse->Render(dc, 1190 * screenWidth, 455 * screenHeight, 0, 24 * screenWidth, 32 * screenHeight, 0, 0, 67, 105, 0, 1, 1, 1, 1);
		sprite->Render(dc, 1220 * screenWidth, 450 * screenHeight, 0, 60 * screenWidth, 40 * screenHeight, 0, 90, 101, 30, 0, 1, 1, 1, 1);
		
		
		if(player.GetGauge() / BLOOD_GAUGE_MAX >=0.9 && !player.GetIsMusou())
		{
			spritekey->Render(dc, 710 * screenWidth, 365 * screenHeight, 0, 15 * screenWidth, 30 * screenHeight, 0, 70, 30, 60, 0, 1, 1, 1, 1);
			sprite->Render(dc, 740 * screenWidth, 360 * screenHeight, 0, 60 * screenWidth, 40 * screenHeight, 0, 30, 101, 30, 0, 1, 1, 1, 1);
		}

		player.UIRender(elapsedTime, dc);
		if (boss.BOSS->Clear())
		{
			SpriteCLEAR->Render(dc, 320 * screenWidth, 300 * screenHeight, 0, 600 * screenWidth, 100 * screenHeight, 0, 1, 1, 1, min(1, clearTimer / 2));
		}
		if (player.GetPlayerHP() <= 0)
		{
			SpriteOVER->Render(dc, 320 * screenWidth, 300 * screenHeight, 0, 600 * screenWidth, 100 * screenHeight, 0, 1, 1, 1, min(1, clearTimer / 2));
		}
		if (boss.BOSS->Boss_Alive())
		{
			spriteHP->Render(dc, 360 * screenWidth, 10 * screenHeight, 0, 480 * screenWidth, 16 * screenHeight, 14, 48, 100, 32, 0, 0, 0, 0, 1);
			spriteHP->Render(dc, 360 * screenWidth, 10 * screenHeight, 0, (480 * (boss.hp / BOSS_MAX)) * screenWidth, 16 * screenHeight, 14, 48, 100 * (boss.hp / BOSS_MAX), 32, 0, 1, 1, 1, 1);
		}
		else
		{
			for (int count = enemy_num, i = 0;count > 0;count /= 10, i++)
			{
				spriteCOUNT->Render(dc, (665 - (i * 23))* screenWidth, 30* screenHeight, 0, 23* screenWidth, 31* screenHeight, 46 * (count % 10), 0, 46, 62, 0, 1, 1, 1, 1);
			}
		}
	}

	


	DirectX::XMStoreFloat4x4(
		&previousViewProjection,
		DirectX::XMLoadFloat4x4(&camera.GetView()) *
		DirectX::XMLoadFloat4x4(&camera.GetProjection()));
}

void SceneGame::DrawGUI()
{
	ImVec2 displaySize = ImGui::GetIO().DisplaySize;
	ImVec2 pos = ImGui::GetMainViewport()->GetWorkPos();
	float width = 210;
	float height = 460;
	ImGui::SetNextWindowPos(ImVec2(pos.x + 10, pos.y + 10), ImGuiCond_Once);
	ImGui::SetNextWindowSize(ImVec2(width, height), ImGuiCond_Once);

	if (ImGui::Begin("SceneGame"))
	{
		if (ImGui::Button("enemy"))
		{
			for (size_t i = 0; i < enemies.size(); ++i)
			{
				if (!enemies[i].enemy->Alive()) continue;
				DefeatEnemy(i);
				break;
			}
		}
		if (ImGui::Button("all_enemy"))
		{
			for (size_t i = 0; i < enemies.size(); ++i) DefeatEnemy(i);
		}
		ImGui::Text("Enemies alive: %d", enemy_num);
		
		ImGui::Checkbox("Show enemy hitboxes", &showEnemyHitBoxes);
		ImGui::SliderFloat("Enemy hit radius", &enemyHitRadius, 0.1f, 30.0f);
		ImGui::SliderFloat("Enemy hit height", &enemyHitHeight, 0.0f, 30.0f);
		if (ImGui::Button("boss"))
		{
			if (boss.BOSS->Boss_Alive())
			{
				boss.hp = 0.0f;
				Boss_Dead = true;
			}
		}
		ImGui::Separator();
		ImGui::Text("Boss");
		ImGui::Text("HP: %.0f", boss.hp);

		ImGui::Separator();

		if (ImGui::CollapsingHeader("Camera",
			ImGuiTreeNodeFlags_DefaultOpen))
		{
			// �r���[�s��̋t�s�񂩂�A�J�����̃��[���h���W�����߂�
			DirectX::XMFLOAT4X4 view = camera.GetView();

			DirectX::XMMATRIX inverseView = DirectX::XMMatrixInverse(
				nullptr,
				DirectX::XMLoadFloat4x4(&view));

			DirectX::XMFLOAT3 cameraPosition;

			DirectX::XMStoreFloat3(
				&cameraPosition,
				inverseView.r[3]);

			DirectX::XMFLOAT3 front = camera.GetFront();
			DirectX::XMFLOAT3 right = camera.GetRight();

			ImGui::Text("Position");
			ImGui::Text("X: %.2f  Y: %.2f  Z: %.2f",
				cameraPosition.x,
				cameraPosition.y,
				cameraPosition.z);

			ImGui::Text("Front direction");
			ImGui::Text("X: %.3f  Y: %.3f  Z: %.3f",
				front.x, front.y, front.z);

			ImGui::Text("Right direction");
			ImGui::Text("X: %.3f  Y: %.3f  Z: %.3f",
				right.x, right.y, right.z);

			DirectX::XMFLOAT3 playerPosition = player.GetPosition();

			float dx = cameraPosition.x - playerPosition.x;
			float dy = cameraPosition.y - playerPosition.y;
			float dz = cameraPosition.z - playerPosition.z;

			float distance = sqrtf(dx * dx + dy * dy + dz * dz);

			ImGui::Text("Distance to player: %.2f", distance);
		}
		
		player.DrawGUI();


	}
	ImGui::End();
}

DirectX::XMFLOAT3 SceneGame::GetEnemyHitCenter(const Enemy& enemy)const
{
	auto center = enemy.GetPos();
	center.y += enemyHitHeight;
	return center;
}

void SceneGame::DefeatEnemy(size_t index)
{
	
	auto& target = enemies[index];
	
	if (!(target.enemy->Alive()))
	{
		return;
	}

	
	target.hp = 0.0f;
	EnemyManager::Instance().Enemy_Set(static_cast<int>(index),false);
}

void SceneGame::Respawn()
{
	if (!(boss.BOSS->Clear()))
	{
		enemy_num = 0;
		for (size_t i = 0; i < enemies.size(); i++)
		{
			enemies[i].hp = enemyMaxHP;
			EnemyManager::Instance().Enemy_Set(static_cast<int>(i), true);
		}
	}
	else
	{
		enemy_num += 1;
	}

}

