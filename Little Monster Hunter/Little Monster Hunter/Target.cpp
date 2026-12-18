#include "Target.h"

Target::Target()
{
	targetModelHandle = MV1LoadModel("Resource/Mutant.mv1");
}

Target::~Target()
{
	MV1DeleteModel(targetModelHandle);
}

void Target::Draw(bool attack)
{
	VECTOR targetModelPos = targetPos;
	targetModelPos.y = 0; // モデルの位置を地面に合わせる
	MV1SetPosition(targetModelHandle, targetModelPos); // モデルの位置を更新
	MV1DrawModel(targetModelHandle);
	float stateProgress = stateTime / attackStartTime; // 攻撃状態の進行度
	int color = GetColor(255, 0, 0); // 通常時の色
	switch (attackState)
	{
	case TargetAttackState::Moving:
		color = GetColor(255, 0, 0); // 通常時の色
		break;
	case TargetAttackState::SetUp:
		color = GetColor(stateProgress * 255, stateProgress * 165, (1 - stateProgress) * 255); // 青色
		break;
	case TargetAttackState::Attacking:
		color = GetColor(255, 165, 0); // 橙色	
		break;
	default:
		break;
	}
	int attackColor = GetColor(255, 255, 0); // 攻撃時の色
	if (attack)
	{
		color = attackColor; // 攻撃時の色に変更
	}
	DrawSphere3D(targetPos, targetRadius, 16, color, GetColor(255, 255, 255), TRUE);
    
}

void Target::DrawHpBar()
{
	VECTOR targetOverHeadPos = VAdd(targetPos, VGet(0, 100, 0)); // ターゲットの頭上の位置
	VECTOR targetHpBarPos = ConvWorldPosToScreenPos(targetOverHeadPos);
	int BarLength = targetMaxHp * 0.5f + 6;
	DrawBox(targetHpBarPos.x - BarLength/2, targetHpBarPos.y, targetHpBarPos.x - BarLength / 2 + BarLength, targetHpBarPos.y + 16, GetColor(255, 255, 255), TRUE);
	DrawBox(targetHpBarPos.x - BarLength/2 + 3, targetHpBarPos.y + 3, targetHpBarPos.x - BarLength / 2 + BarLength - 3, targetHpBarPos.y + 13, GetColor(100, 100, 100), TRUE);
	DrawBox(targetHpBarPos.x - BarLength/2 + 3, targetHpBarPos.y + 3, targetHpBarPos.x - BarLength / 2 + 3 + targetHp * 0.5f, targetHpBarPos.y + 13, GetColor(255, 0, 0), TRUE);
}

void Target::Update(float deltaTime, VECTOR playerPos)
{
	switch (attackState)
	{
	case TargetAttackState::Moving:
	{
		moveDirection = VSub(playerPos, targetPos); // プレイヤーの位置に向かう方向を計算
		moveDirection.y = 0; // y方向の移動を無効化
		float distance = VSize(moveDirection); // プレイヤーとの距離を計算
		if (distance < stopDistance)
		{
			attackState = TargetAttackState::SetUp;
			break;
		}
		moveDirection = VNorm(moveDirection); // 正規化して単位ベクトルにする
		VECTOR moveStep = VScale(moveDirection, moveSpeed * deltaTime); // 移動量を計算
		targetPos = VAdd(targetPos, moveStep); // ターゲットの位置を更新
		break;
	}
	case TargetAttackState::SetUp:
	{
		stateTime += deltaTime;
		if (stateTime >= attackStartTime)
		{
			attackState = TargetAttackState::Attacking;
			stateTime = 0.0f; // 攻撃準備時間をリセット
		}
		break;
	}
	case TargetAttackState::Attacking:
	{

		stateTime += deltaTime;
		if(stateTime >= appearanceChangeTime)
		{
			attackState = TargetAttackState::Moving;
			stateTime = 0.0f; // 攻撃時間をリセット
		}
		break;

	}
	}
}

void Target::TakeDamage(float damage)
{
	if(!isHitThisAttack) //まだヒットしていない場合のみ
	{
		targetHp -= damage;
		if (targetHp < 0)
		{
			targetHp = 0; // HPが0未満にならないようにする
		}
		isHitThisAttack = true; // ヒットフラグを立てる
	}
}

void Target::Reset()
{
	targetPos = VGet(0, 50, 100); // ターゲットの位置を初期位置にリセット
	targetHp = targetMaxHp; // HPを最大値にリセット
	isHitThisAttack = false; // ヒットフラグをリセット
	moveDirection = VGet(0, 0, 0); // 移動方向をリセット
	attackState = TargetAttackState::Moving; // 攻撃状態を移動にリセット
	stateTime = 0.0f; // 状態時間をリセット
}