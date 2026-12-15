#pragma once

#include"Object.h"

#include"ModelRenderer.h"
#include"Animation.h"

#include <Effect.h>
#include <EffectManager.h>
#include <audio.h>


class Boss
{
public:
	Boss(DirectX::XMFLOAT3 pos);
	~Boss();

	void Update(float elapsedTime);

	void Render(const RenderContext& immediate_context, ModelRenderer* renderer);

	bool Boss_Alive() { return alive; }

	void Boss_Set(bool alive) 
	{
		if(!(this->alive))
		{ 
			middle_boss.position = { 0,-25,0 };
			boss.position = { 0,-25,0 };
			middle_boss_count = 0;
		}
		this->alive=alive; 
		
		
	}

	void Boss_Dead(bool dead)
	{
		this->dead = dead;
	}

	void Boss_Chage() 
	{
		boss_count+=1;
		if (boss_count > 2)clear = true;
		this->dead = false;
	}

	bool Clear() { return clear; }

	DirectX::XMFLOAT3 GetPos() { return boss.position; }

	void TargetPos(DirectX::XMFLOAT3 pos)
	{
		Target = pos;
	}

	Animation* GetMiddleAnimation() { return middle_boss_anime.get(); }


	Animation* GetBossAnimation() { return boss_anime.get(); }

	bool Get_Middle_Jump() { return middle_boss_Jump; }
	int GET_boss_count() { return boss_count; }
private:
	//ボス
	Object boss;
	unique_ptr<Animation> boss_anime;

	Object weapon;


	//中ボス
	Object middle_boss;
	unique_ptr<Animation> middle_boss_anime;

	//AIぽい用の位置情報
	DirectX::XMFLOAT3 arrive_position = { 0,0,0 };

	//たどり着いたかどうか
	bool alive = true;

	//死んだか
	bool dead = false;

	//生きてるか
	bool arrive = true;

	//死ぬときのアニメーション用
	bool dyingStarted = false;

	//中ボス。ボスを分けるため
	int boss_count = 0;

	//クリア
	bool clear = false;

	//中ぼすタイマー
	float middle_boss_timer = 0;

	//タイマー
	float timer = 0;

	bool middle_boss_Jump = false;
	int middle_boss_count = 0;

	bool idle_anime = true;
	bool walk_anime = true;
	bool attack_anime = false;

	//エフェクト
	Effect* midle_effect=nullptr;
	Effect* boss_jump_effect = nullptr;
	Effect* boss_slash_effect = nullptr;
	Effect* boss_attack_effect = nullptr;
	Effect* Boss_Death_Effect = nullptr;

	bool landingEffectPlayed = false;
	float deathTimer = 0.0f;
	bool deathEffectPlayed = false;

	//ジャンプ用
	bool jump_effect_play;
	bool boss_jump;
	bool boss_slash;


	Effekseer::Handle Effect_handle = -1;

	DirectX::XMFLOAT3 Target;

	std::unique_ptr<audio_source_voice> Jumpsounnd = nullptr;
	std::unique_ptr<audio_source_voice> JumpAttacksounnd[2];
	std::unique_ptr<audio_source_voice> Walksounnd;
	std::unique_ptr<audio_source_voice> Attacksounnd;
	std::unique_ptr<audio_source_voice> Deadsounnd = nullptr;

};