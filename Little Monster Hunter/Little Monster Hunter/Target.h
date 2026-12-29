#pragma once
#include "DxLib.h"
#include"AnimData.h"

enum class TargetAttackState
{
	Moving,
	SetUp,
	Attacking,
};

class Target
{
public:
	Target();
	~Target();
	void Draw(bool attackHit);
	void Update(float deltaTime, VECTOR playerPos);
	bool TargetIsAttacking() const { return attackState == TargetAttackState::Attacking; }
	VECTOR GetPos() const { return targetPos; } // ターゲットの位置を取得する関数
	float GetRadius() const { return targetRadius; } // ターゲットの半径を取得する関数
	void TakeDamage(float damage);
	bool IsDead() const { return targetHp <= 0; } // ターゲットが死んでいるかどうかを取得する関数
	void ResetHitFlag() { isHitThisAttack = false; } // ヒットフラグをリセットする関数
	void TargetHpDraw() const { DrawFormatString(10, 50, GetColor(255, 255, 255), "Target HP: %.1f", targetHp); } // ターゲットのHPを描画する関数
	bool IsAttackActive() const { return attackState == TargetAttackState::Attacking && stateTime <= attackDuration; } // 攻撃判定が有効かどうかを取得する関数
	void DrawHpBar();
	void Reset();
	void ApplyRotation(float deltaTime, VECTOR playerPos);
	float GetCapsuleRadius()const { return capsuleRadius; };
	VECTOR GetCapsuleTopPos() const { return VAdd(targetPos, VGet(0, capsuleRadius, 0)); };
	VECTOR GetCapsuleBottomPos() const { return VAdd(targetPos, VGet(0, -capsuleRadius, 0)); }
private:
	int targetModelHandle = -1; // ターゲットのモデルハンドル
	VECTOR targetPos = VGet(0, 80, 100); // ターゲットの位置
	float targetRadius = 100.0f; // ターゲットの半径
	float capsuleRadius = 50.0f; // カプセルの半径
	float targetHp = 100.0f; // ターゲットの体力
	float targetMaxHp = 100.0f; // ターゲットの最大体力
	bool isHitThisAttack = false; // 今回の攻撃でヒットしたかどうか
	float moveSpeed = 50.0f; // ターゲットの移動速度
	VECTOR moveDirection = VGet(0, 0, 0); // ターゲットの移動方向
	float stopDistance = 80.0f; // プレイヤーとの距離
	TargetAttackState attackState = TargetAttackState::Moving; // ターゲットの攻撃状態
	float stateTime = 0.0f; // 攻撃準備の時間
	float attackStartTime = 1.0f; // 攻撃開始までの時間
	float attackDuration = 0.1f; // 判定が有効な時間
	float appearanceChangeTime = 0.5f; // 見た目の持続時間
	float yawAngle = 0.0f; // ターゲットの回転角度
	COLOR_F targetColor; // ターゲットの色
	AnimData walkAnim;
	AnimData LoadAnim(const char* path);
	float walkTime = 0.0f;//歩行アニメの現在の時間
	float walkAnimSpeed = 20.0f;//歩行アニメの再生速度
};

