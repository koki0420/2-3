#pragma once

#include"ModelRenderer.h"
#include"Object.h"
#include"Animation.h"

#include "Effect.h"
#include "EffectManager.h"
#include <Sprite.h>
#include <audio.h>

//エネミー
class Enemy
{
public:
	
	Enemy(DirectX::XMFLOAT3 pos);
	~Enemy();
	//更新処理
	void Update(float elapsedTime);
	//描画処理
	void Render(const RenderContext& immediate_context, ModelRenderer* renderer);

	bool Alive(){return alive;}

	void enemy_set(bool alive);

	DirectX::XMFLOAT3 GetPos() const { return enemy.position; };

	void SetPos(const DirectX::XMFLOAT3 pos)
	{
		enemy.position = pos;
	}

	void TargetPos(DirectX::XMFLOAT3 pos)
	{
		Target = pos;
		Target.y = -15;
	}

	Animation* GetEnemyAnimation() { return enemy_anime.get(); }

	void SetKnockBack(bool knock, bool Blood) { knockback = knock;Blood_Attack = Blood; }

	bool GetKnockBack() { return knockback; }

	void SetDisPlay(bool DisPlay) { display = DisPlay; }

	bool GetBlood(int index) { return Blood_Get[index]; }
	
	void SetBlood(int index,bool b) { Blood_Get[index] = b; }
	
private:
	Object enemy;
	Object Blood[3];
	unique_ptr<Animation> enemy_anime;
	bool Blood_Get[3];
	bool Blood_Display[3];


	DirectX::XMFLOAT3 Target;

	DirectX::XMFLOAT3 arrive_position = { 0,0,0 };

	bool idle_anime = true;
	bool walk_anime = true;
	bool attack_anime = true;
	bool death_anime = true;
	bool Hit_anime = true;

	bool alive=true;
	bool arrive = true;
	bool display=true;

	float Blood_timer[3] ;

	float timer = 0;
	float nextTimer = 0;

	bool knockback = false;
	float knockback_length = 2.0f;

	bool Blood_Attack = false;
	float vertical_velocity = 0.0f;


	Effect* DeathEffect = nullptr;
	

	std::unique_ptr<audio_source_voice> Deadsounnd = nullptr;
};