#include "Target.h"
#include <math.h>

Target::Target()
{
	targetModelHandle = MV1LoadModel("Resource/Mutant.mv1");
	walkAnim = LoadAnim("Resource/Mutant Walking.mv1");
	MV1SetAttachAnimBlendRate(targetModelHandle, walkAnim.attach, 1.0f);
	targetColor = MV1GetMaterialDifColor(targetModelHandle, 0);
}

Target::~Target()
{
	MV1DeleteModel(targetModelHandle);
	MV1DeleteModel(walkAnim.handle);
}

void Target::Draw(bool attack)
{
	VECTOR targetModelPos = targetPos;
	targetModelPos.y = 0; // モデルの位置を地面に合わせる
	MV1SetPosition(targetModelHandle, targetModelPos); // モデルの位置を更新
	float stateProgress = stateTime / attackStartTime; // 攻撃状態の進行度
	COLOR_F currentColor = targetColor; // デフォルトの色を設定
	switch (attackState)
	{
	case TargetAttackState::Moving:
		currentColor; // 通常時の色
		break;
	case TargetAttackState::SetUp:
		currentColor = GetColorF(stateProgress, stateProgress * 0.65f, 1 - stateProgress,1.0f); // 青色
		break;
	case TargetAttackState::Attacking:
		currentColor = GetColorF(1.0f, 0.65f, 0.0f,1.0f); // 橙色	
		break;
	default:
		break;
	}
	if (attack)
	{
		currentColor = GetColorF(1.0f, 1.0f, 0.0f,1.0f); // 攻撃時の色に変更
	}
	MV1SetMaterialDifColor(targetModelHandle, 0, currentColor); // モデルの色を更新
	MV1DrawModel(targetModelHandle);
	//DrawCapsule3D(GetCapsuleTopPos(), GetCapsuleBottomPos(), capsuleRadius, 16, GetColor(0, 255, 255), GetColor(255, 255, 255), FALSE);
}

void Target::DrawHpBar()
{
	VECTOR targetOverHeadPos = VAdd(targetPos, VGet(0, 140, 0)); // ターゲットの頭上の位置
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
		walkTime += walkAnimSpeed * deltaTime;
		if (walkTime > walkAnim.totalTime)
		{
			walkTime = 0.0f;
		}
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
			if (stateTime >= appearanceChangeTime)
			{
				attackState = TargetAttackState::Moving;
				stateTime = 0.0f; // 攻撃時間をリセット
			}
		
			break;

		}
	}
	MV1SetAttachAnimTime(targetModelHandle, walkAnim.attach, walkTime);
	ApplyRotation(deltaTime, playerPos); // ターゲットの回転を更新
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
	targetPos = VGet(0, 80, 100); // ターゲットの位置を初期位置にリセット
	targetHp = targetMaxHp; // HPを最大値にリセット
	isHitThisAttack = false; // ヒットフラグをリセット
	moveDirection = VGet(0, 0, 0); // 移動方向をリセット
	attackState = TargetAttackState::Moving; // 攻撃状態を移動にリセット
	stateTime = 0.0f; // 状態時間をリセット
	yawAngle = 0.0f; // 回転角度をリセット
}

void Target::ApplyRotation(float deltaTime, VECTOR playerPos)
{
	VECTOR targetToPlayer = VSub(playerPos, targetPos); // ターゲットからプレイヤーへのベクトルを計算
	targetToPlayer.y = 0; // y方向の回転を無効化
	float targetYaw = atan2f(targetToPlayer.x, targetToPlayer.z); // ターゲットの向きを計算
	float rotationSpeed = 5.0f; // 回転速度を設定
	// 現在の角度と目標の角度の差を計算
	float angleDifference = targetYaw - yawAngle;
	// 角度差が180度を超える場合、反対方向に回転するように調整
	if (angleDifference > DX_PI_F)
	{
		angleDifference -= DX_PI_F * 2.0f;
	}
	else if (angleDifference < -DX_PI_F)
	{
		angleDifference += DX_PI_F * 2.0f;
	}
	// 回転速度に基づいて角度を更新
	yawAngle += angleDifference * rotationSpeed * deltaTime;
	if(yawAngle > DX_PI_F)
	{
		yawAngle -= DX_PI_F * 2.0f;
	}
	else if(yawAngle < -DX_PI_F)
	{
		yawAngle += DX_PI_F * 2.0f;
	}
	MV1SetRotationXYZ(targetModelHandle, VGet(0, yawAngle + DX_PI_F, 0)); // ターゲットモデルの回転を更新
}

AnimData Target::LoadAnim(const char* path)
{
	AnimData data;
	data.handle = MV1LoadModel(path);
	data.attach = MV1AttachAnim(targetModelHandle, 0, data.handle);
	data.totalTime = MV1GetAttachAnimTotalTime(targetModelHandle, data.attach);
	MV1SetAttachAnimBlendRate(targetModelHandle, data.attach, 0.0f);
	return data;
}
