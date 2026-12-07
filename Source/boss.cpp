#include"boss.h"
#include <ctime>
#include <imgui.h>
#include <Graphics.h>
#include <AudioResource.h>

#define Y 25

Boss::Boss(DirectX::XMFLOAT3 pos)
{
	arrive_position = { 0,-15,0 };

	boss.position = pos;
	boss.position.y = -Y;
    boss.scale = { 0.4f,0.4f,0.4f };
    boss.model = std::make_unique<Model>("Data/Model/Enemy/enemy_boss.mdl");

	weapon.position = { 0,15,0 };
	weapon.scale = { 0.5f,0.5f,0.5f };
	weapon.model = std::make_unique<Model>("Data/Model/Weapon/Sword.mdl");

	middle_boss.position = pos;
	middle_boss.position.y = -30;
	middle_boss.scale = { 0.5f,0.5f,0.5f };
	middle_boss.model = std::make_unique<Model>("Data/Model/Enemy/enemy_midle.mdl");

	boss_count = 0;

	boss_anime= std::make_unique<Animation>(*boss.model);
	middle_boss_anime = std::make_unique<Animation>(*middle_boss.model);
	middle_boss_Jump = true;

	alive = false;

	//-3, 43,0.495

	midle_effect = EffectManager::Instance().CreateEffect("Data/Effect/midle_enemy_smash.efkefc");
	boss_jump_effect = EffectManager::Instance().CreateEffect("Data/Effect/enemy_lastboss_sowrd.efkefc");
	boss_slash_effect = EffectManager::Instance().CreateEffect("Data/Effect/enemy_lastboss_slash.efkefc");
	boss_attack_effect = EffectManager::Instance().CreateEffect("Data/Effect/Boss_circle.efkefc");
	Boss_Death_Effect = EffectManager::Instance().CreateEffect("Data/Effect/enemy_Death.efkefc");

	jump_effect_play = true;
	boss_jump = true;
	boss_slash = true;

	landingEffectPlayed = true;

	Jumpsounnd = std::make_unique< audio_source_voice>(AudioResource::audio_buffers[13]);
	JumpAttacksounnd[0] = std::make_unique< audio_source_voice>(AudioResource::audio_buffers[14]);
	JumpAttacksounnd[1] = std::make_unique< audio_source_voice>(AudioResource::audio_buffers[15]);
	Walksounnd = std::make_unique< audio_source_voice>(AudioResource::audio_buffers[16]);
	Attacksounnd = std::make_unique< audio_source_voice>(AudioResource::audio_buffers[17]);
	Deadsounnd = std::make_unique< audio_source_voice>(AudioResource::audio_buffers[12]);

}

Boss::~Boss()
{

}

void Boss::Update(float elapsedTime)
{
	timer += elapsedTime;

	float middle_boss_direction = DirectX::XMVectorGetX
	(DirectX::XMVector3Length
	(DirectX::XMVectorSubtract
	(DirectX::XMLoadFloat3(&Target), DirectX::XMLoadFloat3(&middle_boss.position))));

	float boss_direction = DirectX::XMVectorGetX
	(DirectX::XMVector3Length
	(DirectX::XMVectorSubtract
	(DirectX::XMLoadFloat3(&Target), DirectX::XMLoadFloat3(&boss.position))));

	//中ボス
	{
		float dx = Target.x - middle_boss.position.x;   // 0 - pos.x
		float dz = Target.z - middle_boss.position.z;

		
		// Y軸回転（Yaw）
		{
			float targetAngle = atan2f(dx, dz);

			float dif = targetAngle - middle_boss.angle.y;

			while (dif > DirectX::XM_PI)  dif -= DirectX::XM_2PI;
			while (dif < -DirectX::XM_PI) dif += DirectX::XM_2PI;

			float turnSpeed = 3.0f * elapsedTime; // rad/s

			if (fabsf(dif) < turnSpeed)
			{
				middle_boss.angle.y = targetAngle;
			}
			else
			{
				middle_boss.angle.y += (dif > 0.0f) ? turnSpeed : -turnSpeed;
			}
		}
	}
	//ボス
	{
		float dx = Target.x - boss.position.x;   // 0 - pos.x
		float dz = Target.z - boss.position.z;

		
		// Y軸回転（Yaw）
		{
			//enemy.angle.y = atan2f(dx, dz);
			float targetAngle = atan2f(dx, dz); 

			float dif = targetAngle - boss.angle.y;

			while (dif > DirectX::XM_PI)  dif -= DirectX::XM_2PI;
			while (dif < -DirectX::XM_PI) dif += DirectX::XM_2PI;

			float turnSpeed = 3.0f * elapsedTime; // rad/s

			if (fabsf(dif) < turnSpeed)
			{
				boss.angle.y = targetAngle;
			}
			else
			{
				boss.angle.y += (dif > 0.0f) ? turnSpeed : -turnSpeed;
			}
		}
	}

	if(!(dead))
	{
		dyingStarted = false;
		//中ボス
		if(boss_count<2)
		{	
			if (middle_boss_count >= 2)
			{
				bool anime = true;
				if (middle_boss_anime->IsPlaying("Jump"))anime = false;
				if (anime)
				{

					middle_boss_anime->PlayAnimation("Jump", false);
					jump_effect_play = false;
					Jumpsounnd->play();
					
				}
				middle_boss_count = 0;
			}
			else
			{
				if (!(middle_boss_anime->IsPlaying()))
				{
					middle_boss_anime->PlayAnimation("Roaring", false);
					attack_anime = true;
					idle_anime = true;
					middle_boss_count += 1;
				}
			}

			if (middle_boss_anime->IsPlaying("Jump") &&
				middle_boss_anime->GetCurrentFrame() >= 52.0f&& middle_boss_anime->GetCurrentFrame() <= 53.0f)
			{
				middle_boss_Jump = false;
				middle_boss.position.y = 50.0f;
				landingEffectPlayed = false;
				
			}
			if (!(middle_boss_Jump))
			{
				if (middle_boss_timer <= 2.0f)
				{
					middle_boss.position.x = Target.x;
					middle_boss.position.z = Target.z;
					boss.position.z = Target.z;
					boss.position.x = Target.x;

					if (!landingEffectPlayed&&middle_boss_timer>1.999f)
					{
						EffectManager::Instance().PlayEffect(boss_attack_effect,{Target.x,-22.0f,Target.z},boss.angle,10.0f);
						landingEffectPlayed = true;
					}
				}
				middle_boss_timer += elapsedTime;
			}
			if (middle_boss_timer >= 4.0f)
			{
				middle_boss.position.y = -30;
				middle_boss_Jump = true;
				middle_boss_timer = 0;
				JumpAttacksounnd[0]->play();
			}
		}
		//ボス
		else if (boss_direction<=100)
		{
			{

				if (attack_anime)
				{
					Walksounnd->stop();
					int i = rand() % 2;
					if (i == 0)
					{
						boss_anime->PlayAnimation("Attack", false);
						EffectManager::Instance().PlayEffect(boss_attack_effect, { boss.position.x,-22.0f,boss.position.z }, boss.angle, 20.0f);
						boss_slash = false;
						Attacksounnd->play();
					}


					if (i == 1)
					{
						boss_anime->PlayAnimation("Jump_Attack", false);
						EffectManager::Instance().PlayEffect(boss_attack_effect, { boss.position.x,-22.0f,boss.position.z }, boss.angle, 20.0f);
						boss_jump = false;
					}

					attack_anime = false;
				}
				else
				{
					if (idle_anime)
					{
						boss_anime->PlayAnimation("Idle",false);
						idle_anime = false;
					}

					if ((int)timer % (5 * (rand() % 6 + 1)) == 0 && !(boss_anime->IsPlaying("Attack")) && !(boss_anime->IsPlaying("Jump_Attack")))
					{
						attack_anime = true;
					}
					if (!(boss_anime->IsPlaying()))idle_anime = true;
				}

			}
		}
		else 
		{
			if (walk_anime)
			{
				boss_anime->PlayAnimation("Walk", false);
				walk_anime = false;
				Walksounnd->play(255);
			}
			if (!(boss_anime->IsPlaying()))walk_anime = true;
			if (boss_anime->IsPlaying("Walk"))
			{
				DirectX::XMVECTOR dis = DirectX::XMVector3Normalize(DirectX::XMVectorSubtract(DirectX::XMLoadFloat3(&Target), DirectX::XMLoadFloat3(&boss.position)));
				DirectX::XMVECTOR new_pos = DirectX::XMVectorAdd(DirectX::XMLoadFloat3(&boss.position), DirectX::XMVectorScale(dis, 0.5f));
				DirectX::XMStoreFloat3(&boss.position, new_pos);
			}
			
		}
	}
	else
	{
		if (!(middle_boss_anime->IsPlaying("Death"))|| !(boss_anime->IsPlaying("Death")))
		{
			if (dyingStarted)
			{
				Walksounnd->stop();
				dead = false;
				if (middle_boss_anime->GetCurrentFrame() >= 250)
				{
					alive = false;
				}
				if (boss_anime->GetCurrentFrame() >= 100)
				{
					alive = false;
				}
			}
		}

		if (boss_count >= 2)
		{
		
			if (!(dyingStarted))
			{
				boss_anime->PlayAnimation("Death", false);
				dyingStarted = true;
				Deadsounnd->play();
				deathTimer = 0.0f;
				deathEffectPlayed = false;
				
			}
		}
		else
		{
			if (!(dyingStarted))
			{
				middle_boss_anime->PlayAnimation("Death", false);
				dyingStarted = true;
				Deadsounnd->play();
				deathTimer = 0.0f;
				deathEffectPlayed = false;
			}
		}
	}

	
	if (boss_count >= 2&& dead)clear=true;
	if (alive)
	{
		
		if (boss_count < 2)
		{
			middle_boss.UpdateTransform();
			if (middle_boss_Jump)
			{
				middle_boss_anime->Update(elapsedTime,true);
			}
		}
		else
		{
			boss.UpdateTransform();
			boss_anime->Update(elapsedTime);

			const char* rightHandName = "RightHand";
			DirectX::XMMATRIX S = DirectX::XMMatrixScaling(weapon.scale.x, weapon.scale.y, weapon.scale.z);
			DirectX::XMMATRIX R = DirectX::XMMatrixRotationRollPitchYaw(weapon.angle.x, weapon.angle.y, weapon.angle.z);
			DirectX::XMMATRIX T = DirectX::XMMatrixTranslation(weapon.position.x, weapon.position.y, weapon.position.z);
			DirectX::XMStoreFloat4x4(&weapon.transform, S* R* T);

			for (const Model::Node& node : boss.model->GetNodes())
			{
				if (strcmp(node.name, rightHandName) == 0)
				{
					DirectX::XMMATRIX w_trans = DirectX::XMLoadFloat4x4(&weapon.transform);
					DirectX::XMMATRIX g_trans = DirectX::XMLoadFloat4x4(&node.globalTransform);
					DirectX::XMMATRIX p_trans = DirectX::XMLoadFloat4x4(&boss.transform);
					w_trans = (w_trans * g_trans) * p_trans;
					DirectX::XMStoreFloat4x4(&weapon.transform, w_trans);

					break;
				}
			}
		}
	}

	//エフェクト
	

	if (middle_boss_anime->GetCurrentFrame()>=70 && !jump_effect_play)
	{
		
		midle_effect->Play(middle_boss.position, 7.0f);
		jump_effect_play = true;
	}

	if (boss_anime->GetCurrentFrame() >= 50 && !boss_jump)
	{
		boss_jump_effect->Play({boss.position.x,boss.position.y,boss.position.z}, 6.0f);
		boss_jump = true;
		JumpAttacksounnd[1]->play();
	}
	
	if (boss_anime->GetCurrentFrame() >= 20 && !boss_slash)
	{
		boss_slash_effect->Play({ boss.position.x,boss.position.y + 30,boss.position.z }, 15.0f);
		boss_slash = true;
	}

	if (dyingStarted)
	{
		deathTimer += elapsedTime;

		if (!deathEffectPlayed)
		{
			if (boss_count >= 2)
			{
				if (deathTimer >= 3.0f)
				{
					EffectManager::Instance().PlayEffect(
						Boss_Death_Effect,
						{boss.position.x,10.0f,boss.position.z},
						boss.angle,
						30.0f);

					deathEffectPlayed = true;
				}
			}
			else
			{
				if (deathTimer >= 4.0f)
				{
					EffectManager::Instance().PlayEffect(
						Boss_Death_Effect,
						{middle_boss.position.x,10.0f,middle_boss.position.z},
						middle_boss.angle,
						30.0f);

					deathEffectPlayed = true;
				}
			}
		}
	}

	

}

void Boss::Render(const RenderContext& immediate_context, ModelRenderer* renderer)
{
	if (alive)
	{
		if (boss_count < 2)
		{
			renderer->Render(immediate_context, middle_boss.transform, middle_boss.model.get(), ShaderId::Lambert);
			
		}
		else
		{
			renderer->Render(immediate_context, boss.transform, boss.model.get(), ShaderId::Lambert);
			renderer->Render(immediate_context, weapon.transform, weapon.model.get(), ShaderId::Lambert);
		}

#if _DEBUG

		if (boss_count < 2)
		{
			//中ボス
			Graphics::Instance().GetShapeRenderer()->DrawSphere(
				{ middle_boss.position.x,-15,middle_boss.position.z },
				70.0f,
				{ 1, 1, 0, 1 });
		}
		else
		{	//ボス
			Graphics::Instance().GetShapeRenderer()->DrawSphere(
				{ boss.position.x,-15,boss.position.z },
				100.0f,
				{ 1, 1, 0, 1 });
		}
		
	
#endif
	}
}