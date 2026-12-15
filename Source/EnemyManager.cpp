#include"EnemyManager.h"
using namespace DirectX;

void EnemyManager::Update(float elapsedTime)
{
	for (auto& enemy : enemies)
	{
		enemy->Update(elapsedTime);
	}
	
		for (int i = 0;i < enemies.size();i += 1)
		{
			if (!(enemies[i]->Alive()))continue;
			for (int j = i + 1; j < enemies.size(); j += 1)
			{
				if (!(enemies[j]->Alive()))continue;

				if (enemies[i]->GetKnockBack() ||
					enemies[j]->GetKnockBack())
				{
					continue;
				}


				XMVECTOR e_pos1 = DirectX::XMLoadFloat3(&enemies[i]->GetPos());
				XMVECTOR e_pos2 = DirectX::XMLoadFloat3(&enemies[j]->GetPos());


				XMVECTOR diff = XMVectorSubtract(e_pos2, e_pos1);

				float distSq =
					XMVectorGetX(XMVector3LengthSq(diff));

				constexpr float radius = 10.0f;
				constexpr float radiusSq = radius * radius;

				if (distSq <= radiusSq)
				{
					float direction = sqrtf(distSq);
					// 正規化（方向ベクトル）
					DirectX::XMVECTOR dir = DirectX::XMVector3Normalize(XMVectorSubtract(e_pos2, e_pos1));

					// めり込み量
					float overlap = (radius - direction) * 0.5f;

					// 押し返し
					DirectX::XMVECTOR offset = DirectX::XMVectorScale(dir, overlap);

					e_pos1 = DirectX::XMVectorSubtract(e_pos1, offset);
					e_pos2 = DirectX::XMVectorAdd(e_pos2, offset);

					// 書き戻し
					DirectX::XMFLOAT3 newPos1, newPos2;
					DirectX::XMStoreFloat3(&newPos1, e_pos1);
					DirectX::XMStoreFloat3(&newPos2, e_pos2);

					enemies[i]->SetPos(newPos1);
					enemies[j]->SetPos(newPos2);
				}

			}


		}
}

void EnemyManager::Render(const RenderContext& immediate_context, ModelRenderer* renderer)
{
	for (auto& enemy : enemies)
	{
		enemy->Render(immediate_context,renderer);
	}
}

void EnemyManager::Enemy_Set(int i, bool Alive)
{
	enemies[i]->enemy_set(Alive);
	if(Alive)
	{
		

		enemies[i]->SetPos({
			-260 + (520/15.0f) * enemy_respawn_w,
			-25,
			-260 + (520/15.0f) * enemy_respawn_h
			});
		switch (enemy_spawn)
		{
		case 0:
			enemy_respawn_w += 1;
			if(enemy_respawn_w>=16)enemy_spawn += 1;
			break;
		case 1:
			enemy_respawn_h += 1;
			if (enemy_respawn_h >= 16)enemy_spawn += 1;
			break;
		case 2:
			enemy_respawn_w -= 1;
			if (enemy_respawn_w <= 0)enemy_spawn += 1;
			break;
		case 3:
			enemy_respawn_h -= 1;
			if (enemy_respawn_h <= 0)enemy_spawn = 0;
			break;
		}
		

	}

}

void EnemyManager::Enemy_display(DirectX::XMFLOAT3 pos)
{
	std::vector<EnemyInfo> enemyList;
	enemyList.reserve(enemies.size());

	for (auto& enemy : enemies)
	{
		enemy->SetDisPlay(false);

		if (!enemy->Alive())
			continue;

		auto epos = enemy->GetPos();

		float dx = epos.x - pos.x;
		float dy = epos.y - pos.y;
		float dz = epos.z - pos.z;

		float distanceSq =
			dx * dx +
			dy * dy +
			dz * dz;

		enemyList.push_back({ enemy.get(), distanceSq });

		enemy->SetDisPlay(false);
	}

	size_t displayCount = min(enemyList.size(), size_t(70));

	if (displayCount > 0 &&
		displayCount < enemyList.size())
	{
		std::nth_element(
			enemyList.begin(),
			enemyList.begin() + displayCount,
			enemyList.end(),
			[](const EnemyInfo& a, const EnemyInfo& b)
			{
				return a.distanceSq < b.distanceSq;
			});
	}
	for (size_t i = 0; i < displayCount; i++)
	{
		enemyList[i].enemy->SetDisPlay(true);
	}
}



