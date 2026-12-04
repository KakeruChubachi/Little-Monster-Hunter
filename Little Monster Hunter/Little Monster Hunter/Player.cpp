#include "Player.h"
#include<math.h>

Player::Player()
{
	/***モデルとアニメのデータを読み込む***/
	modelHandle = MV1LoadModel("Resource/character.mv1");
	drawAnim = LoadAnim("Resource/Draw A Great Sword 2.mv1");
	attackAnim = LoadAnim("Resource/Great Sword Slash 2.mv1");
	walkAnim = LoadAnim("Resource/Walking_1.mv1");
	drawWalkAnim = LoadAnim("Resource/Great_Sword_Walk_3.mv1");
	sheathAnim = LoadAnim("Resource/Sheath A Great Sword 1.mv1");
	avoidanceAnim = LoadAnim("Resource/Sprinting Forward Roll.mv1");
	MV1SetPosition(modelHandle, modelPos);

	/***最初のブレンド率を設定する***/
	MV1SetAttachAnimBlendRate(modelHandle, walkAnim.attach, 1.0f);

	/***右手のフレーム番号を探す***/
	rightHandFrame = MV1SearchFrame(modelHandle, "mixamorig:RightHand");

	swordMesh = 1;// 剣のメッシュ番号。MeshNumの表示で確認した
	MV1SetMeshVisible(modelHandle, swordMesh, FALSE);
}

Player::~Player()
{
	MV1DeleteModel(modelHandle);
	MV1DeleteModel(walkAnim.handle);
	MV1DeleteModel(attackAnim.handle);
	MV1DeleteModel(drawAnim.handle);
	MV1DeleteModel(drawWalkAnim.handle);
	MV1DeleteModel(sheathAnim.handle);
	MV1DeleteModel(avoidanceAnim.handle);
}

void Player::Update(float deltaTime)
{
	if(!isAttacking && !isDrawing && !isSheathing && !isAvoiding)
	{
		Move(VGet(0, 0, 0), deltaTime);
	}
	Attack(deltaTime);
	UpdateDraw(deltaTime);
	UpdateSheath(deltaTime);
	ApplyAnimTimes();
	ApplyRotation();
	UpdateBladeTip();
	UpdateAvoidance(deltaTime);
}


void Player::Draw()
{
	MV1DrawModel(modelHandle);
	if (IshitActive())
	{
		DrawCapsule3D(judgePos, bladeTip,capsuleRadius, 16, GetColor(0, 255, 255), GetColor(255, 255, 255), FALSE);
	}
	DrawFormatString(10, 30, GetColor(255, 255, 255), "AttackProgress:%.2f", attackProgress);
	DrawFormatString(10, 70, GetColor(255, 255, 255), "PlayerHp:%d", playerHp);
	DrawFormatString(10, 90, GetColor(255, 255, 255), "isInvincible:%d", isInvincible);
	DrawFormatString(10, 110, GetColor(255, 255, 255), "AvoidanceAttach:%d", avoidanceAnim.attach);
	DrawFormatString(10, 130, GetColor(255, 255, 255), "AvoidanceAnimTime:%.2f", avoidanceAnim.totalTime);
}

void Player::TakeDamage(int damage)
{
	if (isInvincible)
	{
		return;
	}
	if (!isDamagedThisAttack)
	{
		playerHp -= damage;
		if (playerHp < 0)
		{
			playerHp = 0;
		}
		isDamagedThisAttack = true;
	}
}

void Player::Reset()
{
	playerHp = 100;
	isDamagedThisAttack = false;
	isInvincible = false;
	isAttacking = false;
	attackProgress = 0.0f;
	isDrawing = false;
	drawProgress = 0.0f;
	isDrawn = false;
	isSheathing = false;
	sheathProgress = 0.0f;
	isAvoiding = false;
	avoidanceTime = 0.0f;
	avoidanceDirection = VGet(0, 0, 0);
	modelPos = VGet(0, 0, 0);
	yRadius = 0.0f;
	walkTime = 0.0f;
	MV1SetPosition(modelHandle, modelPos);
	MV1SetAttachAnimBlendRate(modelHandle, walkAnim.attach, 1.0f);
	MV1SetAttachAnimBlendRate(modelHandle, attackAnim.attach, 0.0f);
	MV1SetAttachAnimBlendRate(modelHandle, drawAnim.attach, 0.0f);
	MV1SetAttachAnimBlendRate(modelHandle, drawWalkAnim.attach, 0.0f);
	MV1SetAttachAnimBlendRate(modelHandle, sheathAnim.attach, 0.0f);
	MV1SetAttachAnimBlendRate(modelHandle, avoidanceAnim.attach, 0.0f);
	MV1SetMeshVisible(modelHandle, swordMesh, FALSE);
}

void Player::UpdateAvoidance(float deltaTime)
{
	if (CheckHitKey(KEY_INPUT_LSHIFT) && !isAttacking && !isDrawing && !isSheathing && !isAvoiding && avoidanceNotPressed)
	{
		isAvoiding = true;
		avoidanceTime = 0.0f;
		avoidanceDirection = VGet(sinf(yRadius), 0, cosf(yRadius));
		MV1SetAttachAnimBlendRate(modelHandle, avoidanceAnim.attach, 1.0f);
		MV1SetAttachAnimBlendRate(modelHandle, GetWalkType().attach, 0.0f);
	}
	if (isAvoiding)
	{
		avoidanceTime += deltaTime;
		isInvincible = (avoidanceTime <= avoidanceInvincibleTime);
		float avoidanceRatio = fmaxf(0.0f, 1.0f - (avoidanceTime / avoidanceLength));//回避速度の割合
		modelPos = VAdd(modelPos ,VScale(avoidanceDirection, avoidanceSpeed * avoidanceRatio * deltaTime));
		MV1SetPosition(modelHandle, modelPos);
		float avoidanceSwordTime = (avoidanceTime / avoidanceLength) * avoidanceAnim.totalTime;
		MV1SetAttachAnimTime(modelHandle, avoidanceAnim.attach, avoidanceSwordTime);
		if (avoidanceLength <= avoidanceTime)
		{
			isAvoiding = false;
			isInvincible = false;
			MV1SetAttachAnimBlendRate(modelHandle, avoidanceAnim.attach, 0.0f);
			MV1SetAttachAnimBlendRate(modelHandle, GetWalkType().attach, 1.0f);
		}
	}
	avoidanceNotPressed = !CheckHitKey(KEY_INPUT_LSHIFT);
}

void Player::Move(VECTOR move,float deltaTime)
{
	float moveSpeed;
	float walkSpeed;
	if (isDrawn)
	{
		moveSpeed = drawMoveSpeed;
		walkSpeed = drawWalkAnimSpeed;
	}
	else
	{
		moveSpeed = normalMoveSpeed;
		walkSpeed = walkAnimSpeed;
	}
	if (CheckHitKey(KEY_INPUT_W))
	{
		move.z += normalMoveSpeed;
	}
	if (CheckHitKey(KEY_INPUT_S))
	{
		move.z -= normalMoveSpeed;
	}
	if (CheckHitKey(KEY_INPUT_A))
	{
		move.x -= normalMoveSpeed;
	}
	if (CheckHitKey(KEY_INPUT_D))
	{
		move.x += normalMoveSpeed;
	}
	if ((move.x != 0) || (move.z != 0))
	{
		VECTOR direction = VNorm(move);
		move = VScale(direction, moveSpeed);
		walkTime += walkSpeed * deltaTime;
		if (walkTime > GetWalkType().totalTime)
		{
			walkTime = 0.0f;
		}
		yRadius = atan2f(move.x, move.z);
	}
	else
	{
		walkTime = 0.0f;
	}
	modelPos = VAdd(modelPos, VScale(move, deltaTime));
	MV1SetPosition(modelHandle, modelPos);
}

void Player::Attack(float deltaTime)
{
	if (CheckHitKey(KEY_INPUT_SPACE) && !isAttacking && attackKeyNotPressed && !isDrawing && isDrawn && !isSheathing && !isAvoiding)
	{
		isAttacking = true;
		MV1SetAttachAnimBlendRate(modelHandle, attackAnim.attach, 1.0f);
		MV1SetAttachAnimBlendRate(modelHandle, GetWalkType().attach, 0.0f);
	}
	if (isAttacking)
	{
		attackProgress += attackAnimSpeed * deltaTime;
		if (attackProgress >= 1.0f)
		{
			isAttacking = false;
			MV1SetAttachAnimBlendRate(modelHandle, attackAnim.attach, 0.0f);
			MV1SetAttachAnimBlendRate(modelHandle, GetWalkType().attach, 1.0f);
			attackProgress = 0.0f;
		}
	}
	
	attackKeyNotPressed = !CheckHitKey(KEY_INPUT_SPACE);
}

AnimData Player::GetWalkType() const
{
	if (isDrawn)
	{
		return drawWalkAnim;
	}
	else
	{
		return walkAnim;
	}
	
}

AnimData Player::LoadAnim(const char* path)
{
	AnimData data;
	data.handle = MV1LoadModel(path);
	data.attach = MV1AttachAnim(modelHandle, 0, data.handle);
	data.totalTime = MV1GetAttachAnimTotalTime(modelHandle, data.attach);
	MV1SetAttachAnimBlendRate(modelHandle,data.attach, 0.0f);
	return data;
}

void Player::UpdateDraw(float deltaTime)
{
	if (CheckHitKey(KEY_INPUT_R) && !isDrawing && drawKeyNotPressed && !isAttacking && !isDrawn && !isSheathing && !isAvoiding)
	{
		isDrawing = true;
		MV1SetMeshVisible(modelHandle, swordMesh, TRUE);
		drawProgress = 0.0f;
		MV1SetAttachAnimBlendRate(modelHandle, drawAnim.attach, 1.0f);
		MV1SetAttachAnimBlendRate(modelHandle, GetWalkType().attach, 0.0f);
	}
	if (isDrawing)
	{
		drawProgress += drawAnimSpeed * deltaTime;
		float drawSwordTime = drawProgress * drawAnim.totalTime;
		MV1SetAttachAnimTime(modelHandle, drawAnim.attach, drawSwordTime);
		if (drawProgress >= 1.0)
		{
			isDrawing = false;
			isDrawn = true;
			MV1SetAttachAnimBlendRate(modelHandle, drawAnim.attach, 0.0f);
			MV1SetAttachAnimBlendRate(modelHandle, GetWalkType().attach, 1.0f);
			drawProgress = 0.0f;
		}
	}
	drawKeyNotPressed = !CheckHitKey(KEY_INPUT_R);
}

void Player::UpdateSheath(float deltaTime)
{
	if (CheckHitKey(KEY_INPUT_F) && !isSheathing && sheathKeyNotPressed && !isAttacking && isDrawn && !isDrawing && !isAttacking && !isAvoiding)
	{
		isSheathing = true;
		sheathProgress = 0.0f;
		MV1SetAttachAnimBlendRate(modelHandle, sheathAnim.attach, 1.0f);
		MV1SetAttachAnimBlendRate(modelHandle, GetWalkType().attach, 0.0f);
	}
	if (isSheathing)
	{
		sheathProgress += sheathAnimSpeed * deltaTime;
		float sheathSwordTime = sheathProgress * sheathAnim.totalTime;
		MV1SetAttachAnimTime(modelHandle, sheathAnim.attach, sheathSwordTime);
		if (sheathProgress >= 1.0)
		{
			isSheathing = false;
			isDrawn = false;
			MV1SetMeshVisible(modelHandle, swordMesh, FALSE);
			MV1SetAttachAnimBlendRate(modelHandle, sheathAnim.attach, 0.0f);
			MV1SetAttachAnimBlendRate(modelHandle, GetWalkType().attach, 1.0f);
			sheathProgress = 0.0f;
		}
	}
	sheathKeyNotPressed = !CheckHitKey(KEY_INPUT_F);
}

void Player::ApplyAnimTimes()
{
	float attackAnimTime = attackProgress * attackAnim.totalTime;
	MV1SetAttachAnimTime(modelHandle, attackAnim.attach, attackAnimTime);
	MV1SetAttachAnimTime(modelHandle, GetWalkType().attach, walkTime);
}

void Player::ApplyRotation()
{
	MV1SetRotationXYZ(modelHandle, VGet(0, yRadius + DX_PI_F, 0));
}

void Player::UpdateBladeTip()
{
	judgePos = MV1GetFramePosition(modelHandle, rightHandFrame);
	MATRIX handLine = MV1GetFrameLocalWorldMatrix(modelHandle, rightHandFrame);
	VECTOR worldPos = VTransform(localBladeTip, handLine);
	bladeTip = worldPos;
}

