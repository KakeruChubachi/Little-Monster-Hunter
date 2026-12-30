#include "DxLib.h"
#include "GridLine.h"
#include"Player.h"
#include"Target.h"
#include <math.h>
#include<string.h>

enum class GameState
{
	Battle,
	Win,
	Lose,
	Title
};
int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int)
{
	DxLib_Init();
	SetBackgroundColor(30, 128, 128);

	// 3D描画の設定
	SetUseZBuffer3D(TRUE);
	SetWriteZBuffer3D(TRUE);
	SetDrawScreen(DX_SCREEN_BACK);

	VECTOR cameraPos = VGet(0, 500, -1000);
	VECTOR cameraPoint = VGet(0, 0, 0);
	VECTOR offset = VGet(0, 500, -1000);
	VECTOR playerPos = VGet(0, 0, 0);
	
	GridLine gridLine;
	Player player;
	Target target;

	LONGLONG frontFrameTime = GetNowHiPerformanceCount(); // 前フレームの時間
	LONGLONG nowTime = GetNowHiPerformanceCount(); // 現在の時間
	float hitStopTime = 0.0f;//攻撃がヒットしたときに止める時間
	bool isBeforeHit = false;//前フレームでヒットしていたかどうか
	GameState gameState = GameState::Title;
	bool hitCheck = false;
	bool attack = false;
	bool attackHit = false;
	bool returnNotKeyPressed = true;
	bool returnNowKeyPressed = false;
	int screenWidth = 640;
	const char* title = "Little Monster Hunter";
	const char* pushButton = "Press Enter to Start";
	const char* controls[] = { "移動：WASD","抜刀：R","納刀：F","攻撃：SPACE","回避：SHIFT" };

	// メインループ
	while (ProcessMessage() == 0)
	{
		returnNowKeyPressed = CheckHitKey(KEY_INPUT_RETURN);
		if(gameState == GameState::Title)
		{		
			if(returnNotKeyPressed && returnNowKeyPressed)
			{
				gameState = GameState::Battle;
			}
		}
		nowTime = GetNowHiPerformanceCount();
		float deltaTime = (nowTime - frontFrameTime) / 1000000.0f; // 前フレームからの経過時間
		frontFrameTime = nowTime;
		if(hitStopTime > 0.0f)
		{
			hitStopTime -= deltaTime;
			deltaTime = 0.0f;
		}
		else
		{
			hitStopTime = 0.0f;
		}
		if (gameState == GameState::Battle)
		{
			player.Update(deltaTime);
			playerPos = player.GetPos();
			hitCheck = HitCheck_Capsule_Capsule(target.GetCapsuleTopPos(), target.GetCapsuleBottomPos(), target.GetCapsuleRadius(), player.GetJudgePos(), player.GetWorldBladeTipPos(), player.GetCapsuleRad());			attack = player.IsAttacking();
			attackHit = player.IshitActive() && hitCheck;
			if (attackHit && !isBeforeHit)
			{
				target.TakeDamage(10.0f);
				hitStopTime = 0.1f;
			}
			else if (!attack)
			{
				target.ResetHitFlag();
			}
			target.Update(deltaTime, playerPos);
			if (target.IsAttackActive())
			{
				VECTOR attackDirection = VSub(target.GetPos(), playerPos);
				attackDirection.y = 0;
				float attackDistance = VSize(attackDirection);
				float stopRange = 80;
				if (attackDistance <= stopRange)
				{
					player.TakeDamage(30);
				}
			}
			else
			{
				player.PlayerResetHit();
			}
		}
		if (target.IsDead() && gameState == GameState::Battle)
		{
			gameState = GameState::Win;
		}
		if (player.IsDead() && gameState == GameState::Battle)
		{
			gameState = GameState::Lose;
		}
		if(gameState == GameState::Win || gameState == GameState::Lose)
		{
			if(returnNotKeyPressed && returnNowKeyPressed)
			{
				gameState = GameState::Title;
				target.Reset();
				player.Reset();
			}
		}
		
		cameraPoint = playerPos;
		cameraPos = VAdd(playerPos, offset);
		ClearDrawScreen();
		if (gameState == GameState::Title)
		{
			SetFontSize(48);
			DrawString((screenWidth - GetDrawStringWidth(title, (int)strlen(title))) / 2, 100, title, GetColor(255, 255, 255));
			SetFontSize(24);
			if (GetNowCount() % 1000 < 500)
			{
				DrawString((screenWidth - GetDrawStringWidth(pushButton, (int)strlen(pushButton))) / 2, 170, pushButton, GetColor(255, 255, 255));
			}
			SetFontSize(16);
			for (int i = 0; i < sizeof(controls) / sizeof(controls[0]); i++)
			{
				DrawString(250, 300 + i * 20, controls[i], GetColor(255, 255, 255));
			}
		}
		else
		{
			SetCameraPositionAndTarget_UpVecY(cameraPos, cameraPoint);
			gridLine.Draw();
			DrawFormatString(10, 10, GetColor(255, 255, 255), "Delta Time: %.6f seconds", deltaTime);
			target.Draw(attackHit);
			target.TargetHpDraw();
			player.Draw();
			target.DrawHpBar();
		}
		if (gameState == GameState::Win)
		{
			DrawString(325, 10, "You Win", GetColor(255, 255, 0));//黄色
		}
		if (gameState == GameState::Lose)
		{
			DrawString(325, 10, "You Lose", GetColor(255, 0, 0));
		}
		ScreenFlip();
		isBeforeHit = attackHit;
		returnNotKeyPressed = !returnNowKeyPressed;
	}
	DxLib_End();
	return 0;
}