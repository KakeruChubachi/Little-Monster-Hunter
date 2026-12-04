#pragma once
#include "DxLib.h"

/*アニメ1つ分のデータ(ファイルのハンドル、アタッチ番号、総時間)*/
struct AnimData
{
	int handle = -1;//アニメのファイルのハンドル
	int attach = -1;//アニメのアタッチ番号
	float totalTime = 0.0f;//アニメの総時間
};

class Player
{
public:
	Player();
	~Player();
	void Update(float deltaTime);
	void Draw();
	VECTOR GetPos() { return modelPos; }
	bool IsAttacking() const { return isAttacking; } // 攻撃中かどうかを取得する関数
	bool IshitActive() const { return (isAttacking && (attackProgress >= attackStartValue) && (attackProgress <= attackEndValue)); }
	VECTOR GetJudgePos() const { return judgePos; } // 攻撃判定の位置を取得する関数
	VECTOR GetWorldBladeTipPos() const { return bladeTip; }
	float GetCapsuleRad() const { return capsuleRadius; }
	float GetAttackProgress() const { return attackProgress; } // 攻撃の進行度を取得する関数
	void TakeDamage(int damage);
	void PlayerResetHit() { isDamagedThisAttack = false; }
	bool IsDead() const { return playerHp <= 0; }
	void Reset();
private:
	/*関数*/
	void Move(VECTOR move, float deltaTime);
	void Attack(float deltaTime);
	AnimData  GetWalkType() const;
	/*アニメのファイルを読み込み、アタッチしてAnimDataで返す*/
	AnimData LoadAnim(const char* path);
	void UpdateDraw(float deltaTime);//抜刀の開始、進行、終了
	void UpdateSheath(float deltaTime);//納刀の開始、進行、終了
	void ApplyAnimTimes();//攻撃と歩行のアニメの時間を設定
	void ApplyRotation();//回転を設定
	void UpdateBladeTip();//手の位置とワールドの剣先を更新
	void UpdateAvoidance(float deltaTime);

	/*リソース*/
	int modelHandle = -1;// モデルのハンドル
	AnimData drawAnim;//抜刀アニメのデータ
	AnimData attackAnim;//攻撃アニメのデータ
	AnimData walkAnim;//歩行アニメのデータ
	AnimData sheathAnim;//納刀アニメのデータ
	AnimData drawWalkAnim;//抜刀歩行アニメのデータ
	AnimData avoidanceAnim;//回避アニメのデータ
	int rightHandFrame = -1;//右手のフレーム番号

	/*位置と向き*/
	float yRadius = 0.0f;// モデルの回転角度
	VECTOR modelPos = VGet(0, 0, 0);// モデルの位置

	/*アニメの再生の状態*/
	float walkTime = 0.0f;// 歩行アニメの現在の時間
	
	/*抜刀の状態*/
	float drawProgress = 0.0f;//抜刀アニメの進行度（０から１）
	bool isDrawing = false;//抜刀アニメを再生中か
	bool isDrawn = false;//抜刀しているか

	/*納刀の状態*/
	float sheathProgress = 0.0f;//納刀アニメの進行度（０から１）
	bool isSheathing = false;//納刀アニメを再生中か

	/*攻撃の状態*/
	bool isAttacking = false; // 攻撃中かどうか
	float attackProgress = 0.0f; // 攻撃の進行度
	VECTOR judgePos = VGet(0, 0, 0); // 攻撃判定の位置
	VECTOR bladeTip = VGet(0, 0, 0);//剣先のワールド座標。毎フレーム更新
	
	/*キー入力の状態*/
	bool drawKeyNotPressed = true;//Rキーが押されてないか
	bool sheathKeyNotPressed = true;//Fキーが押されてないか
	bool attackKeyNotPressed = true; // 攻撃キーが押されていないかどうか
	bool avoidanceNotPressed = true;//回避キーが押されていないか

	/*調整用の値*/
	VECTOR localBladeTip = VGet(107, 79, 14);//手のフレームから見た剣先の位置
	float capsuleRadius = 20.0f;//剣の判定（カプセル）の半径
	float  attackStartValue = 0.48f; //判定が有効になり始める進行度（０から１）
	float attackEndValue = 0.62f; //判定が有効な最後の進行度（０から１）
	float walkAnimSpeed = 27.0f;//毎秒進める歩行アニメの速さ
	float drawWalkAnimSpeed = walkAnimSpeed;//毎秒進める抜刀歩行アニメの速さ
	float attackAnimSpeed = 0.5f;//攻撃アニメの進める速さ(1/秒数)(0.5なら全体で2秒)
	float drawAnimSpeed = 0.5f;//抜刀アニメの進める速さ(1/秒数)(0.5なら全体で2秒)
	float sheathAnimSpeed = 0.5f;//納刀アニメの進める速さ(1/秒数)(0.5なら全体で2秒)
	int swordMesh = -1;//MV1SetMeshVisible で、体の方を消して、見た目で確認した
	bool isDamagedThisAttack = false;//攻撃を受けているか
	float avoidanceLength = 0.7f;//回避の長さ
	float avoidanceSpeed = 1000.0f/1.5f;//回避速度

	/*PlayerStatus*/
	float normalMoveSpeed = 500.0f; // 移動速度
	float drawMoveSpeed = 250.0f;//抜刀時の移動速度
	int playerHp = 100;//プレイヤーの体力
	int playerMaxHp = 100;//プレイヤーの最大体力
	
	//回避の状態
	bool isAvoiding = false;//回避中かどうか
	float avoidanceTime = 0.0f;//回避経過時間
	VECTOR avoidanceDirection = VGet(0, 0, 0);//回避方向
	float avoidanceInvincibleTime = avoidanceLength / 2;//回避中の無敵時間
	bool isInvincible = false;//無敵中かどうか
};

