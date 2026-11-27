//======================================================================================
// 
// 3Dアクションゲーム_MASTER KEY[particle.cpp]
// 
//======================================================================================
#include "particle.h"
#include "effect.h"
#include "color.h"
#include "input.h"

// マクロ定義
#define MOVE_PARTICLE	(20)		// パーティクル移動量のランダム数
#define MOVE_ADJUST		(0.25f)		// 移動量の値を指定
#define MOVE_MIN		(0.5f)		// 最低限の移動量
#define ANGLE_DOUBLE	(629)		// 角度の最大数(*2)
#define MAX_ANGLE		(314)		// 角度の最大数
#define ANGLE_ADJUST	(100.0f)	// 角度の値を指定
#define COL_MAX			(1000)		// 色の最大数
#define MAX_EXPLOSION	(5)			// 爆発(重力なし)の最大数
#define MAX_GRAVITY		(1)			// 爆発(重力あり)の最大数
#define SIZE_EXPLOSION	(5.0f)		// 爆発(重力なし)の大きさ
#define	ELIFE_EXPLOSION	(45)		// 爆発(重力なし)の寿命[effect]
#define SIZE_GRAVITY	(15.0f)		// 爆発(重力あり)の大きさ
#define	ELIFE_GRAVITY	(60)		// 爆発(重力あり)の寿命[effect]
#define MAX_RUSH		(2)			// ラッシュの最大数
#define SPEED_EXPLOSION	(0.05f)		// 速度制限
#define ELIFE_COINS		(10)		// コインの寿命[effect]
#define MAX_LANDING		(5)			// 着地の最大数
#define RAND_COLOR		((float)(rand() % COL_MAX) / COL_MAX)	// 配色のランダム

// グローバル変数
Particle g_aParticle[MAX_PARTICLE];	// パーティクルの情報

//======================================================================================
// パーティクルの初期化処理
//======================================================================================
void InitParticle(void)
{
	// 情報の初期化
	for (int nCntParticle = RESET_DATA; nCntParticle < MAX_PARTICLE; nCntParticle++)
	{
		g_aParticle[nCntParticle].pos = D3DXVECTOR3(0.0f, 0.0f, 0.0f);	// 位置情報の初期化
		g_aParticle[nCntParticle].type = PARTICLETYPE_NONE;				// 種類の初期化
		g_aParticle[nCntParticle].col = COLOR_WHITE;					// 色の初期化
		g_aParticle[nCntParticle].nLife = RESET_DATA;					// 発生時間の初期化
		g_aParticle[nCntParticle].bUse = false;							// 使用状態の初期化
	}
}

//======================================================================================
// パーティクルの終了処理
//======================================================================================
void UninitParticle(void)
{

}

//======================================================================================
// パーティクルの更新処理
//======================================================================================
void UpdateParticle(void)
{
	D3DXVECTOR3 pos;	// 粒子の位置情報
	D3DXVECTOR3 move;	// 粒子の移動量
	D3DXCOLOR col;		// 色の設定
	float fRadius;		// 半径の設定
	int nLife;			// 粒子の寿命

	// パーティクルの確認
#ifdef _DEBUG
	if (GetKeyboardTrigger(DIK_0) == true)
	{
		SetParticle(PARTICLETYPE_EXPLOSION, D3DXVECTOR3(0.0f, 50.0f, 0.0f), COLOR_GREEN, PLIFE_EXPLOSION);	// 爆発(重力なし)
	}
	if (GetKeyboardTrigger(DIK_1) == true)
	{
		SetParticle(PARTICLETYPE_GRABITY, D3DXVECTOR3(0.0f, 50.0f, 0.0f), COLOR_ORANGE, PLIFE_EXPLOSION);	// 爆発(重力あり)
	}
#endif

	for (int nCntParticle = RESET_DATA; nCntParticle < MAX_PARTICLE; nCntParticle++)
	{
		if (g_aParticle[nCntParticle].bUse == true)
		{ // パーティクルが使用されている場合
			switch (g_aParticle[nCntParticle].type)
			{
			case PARTICLETYPE_EXPLOSION:	// 爆発(重力なし)パーティクル
				for (int nCntAppear = RESET_DATA; nCntAppear < MAX_EXPLOSION; nCntAppear++)
				{
					move.x	= (sinf((float)(rand() % ANGLE_DOUBLE - MAX_ANGLE) / ANGLE_ADJUST) * (float)(rand() % MOVE_PARTICLE) / MOVE_ADJUST + MOVE_MIN) * SPEED_EXPLOSION;	// 移動量X
					move.y	= (cosf((float)(rand() % ANGLE_DOUBLE - MAX_ANGLE) / ANGLE_ADJUST) * (float)(rand() % MOVE_PARTICLE) / MOVE_ADJUST + MOVE_MIN) * SPEED_EXPLOSION;	// 移動量Y
					move.z	= (cosf((float)(rand() % ANGLE_DOUBLE - MAX_ANGLE) / ANGLE_ADJUST) * (float)(rand() % MOVE_PARTICLE) / MOVE_ADJUST + MOVE_MIN) * SPEED_EXPLOSION;	// 移動量Z
					col		= g_aParticle[nCntParticle].col;
					fRadius = SIZE_EXPLOSION;
					nLife	= ELIFE_EXPLOSION;
					pos		= g_aParticle[nCntParticle].pos;	// 発生位置
					SetEffect(pos, move, col, EFFECTTYPE_EXPLOSION, 0.0f, nLife, fRadius);
				}
				break;

			case PARTICLETYPE_GRABITY:	// 爆発(重力あり)パーティクル
				for (int nCntAppear = RESET_DATA; nCntAppear < MAX_GRAVITY; nCntAppear++)
				{
					move.x = (sinf((float)(rand() % ANGLE_DOUBLE - MAX_ANGLE) / ANGLE_ADJUST) * (float)(rand() % MOVE_PARTICLE) / MOVE_ADJUST + MOVE_MIN) * SPEED_EXPLOSION;	// 移動量X
					move.y = (cosf((float)(rand() % ANGLE_DOUBLE - MAX_ANGLE) / ANGLE_ADJUST) * (float)(rand() % MOVE_PARTICLE) / MOVE_ADJUST + MOVE_MIN) * SPEED_EXPLOSION;	// 移動量Y
					move.z = (cosf((float)(rand() % ANGLE_DOUBLE - MAX_ANGLE) / ANGLE_ADJUST) * (float)(rand() % MOVE_PARTICLE) / MOVE_ADJUST + MOVE_MIN) * SPEED_EXPLOSION;	// 移動量Z
					col = g_aParticle[nCntParticle].col;
					fRadius = SIZE_GRAVITY;
					nLife = ELIFE_GRAVITY;
					pos = g_aParticle[nCntParticle].pos;	// 発生位置
					SetEffect(pos, move, col, EFFECTTYPE_GRAVITY, 0.0f, nLife, fRadius);
				}
				break;

			case PARTICLETYPE_COINS:	// コインパーティクル
				for (int nCntAppear = RESET_DATA; nCntAppear < MAX_GRAVITY; nCntAppear++)
				{
					move.x = (sinf((float)(rand() % ANGLE_DOUBLE - MAX_ANGLE) / ANGLE_ADJUST) * (float)(rand() % MOVE_PARTICLE) / MOVE_ADJUST + MOVE_MIN) * SPEED_EXPLOSION;	// 移動量X
					move.y = (cosf((float)(rand() % ANGLE_DOUBLE - MAX_ANGLE) / ANGLE_ADJUST) * (float)(rand() % MOVE_PARTICLE) / MOVE_ADJUST + MOVE_MIN) * SPEED_EXPLOSION;	// 移動量Y
					move.z = (cosf((float)(rand() % ANGLE_DOUBLE - MAX_ANGLE) / ANGLE_ADJUST) * (float)(rand() % MOVE_PARTICLE) / MOVE_ADJUST + MOVE_MIN) * SPEED_EXPLOSION;	// 移動量Z
					col = g_aParticle[nCntParticle].col;
					fRadius = SIZE_EXPLOSION;
					nLife = ELIFE_COINS;
					pos = g_aParticle[nCntParticle].pos;	// 発生位置
					SetEffect(pos, move, col, EFFECTTYPE_EXPLOSION, 0.0f, nLife, fRadius);
				}
				break;

			case PARTICLETYPE_LANDING:	// 着地パーティクル
				for (int nCntAppear = RESET_DATA; nCntAppear < MAX_LANDING; nCntAppear++)
				{
					move.x = (sinf((float)(rand() % ANGLE_DOUBLE - MAX_ANGLE) / ANGLE_ADJUST) * (float)(rand() % 50) / MOVE_ADJUST + 2.0f) * SPEED_EXPLOSION;	// 移動量X
					move.y = 0.0f;	// 移動量Y
					move.z = (cosf((float)(rand() % ANGLE_DOUBLE - MAX_ANGLE) / ANGLE_ADJUST) * (float)(rand() % 50) / MOVE_ADJUST + 2.0f) * SPEED_EXPLOSION;	// 移動量Z
					col = g_aParticle[nCntParticle].col;
					fRadius = SIZE_EXPLOSION;
					nLife = ELIFE_COINS;
					pos = g_aParticle[nCntParticle].pos;	// 発生位置
					SetEffect(pos, move, col, EFFECTTYPE_MOVING, 0.0f, nLife, fRadius);
				}
				break;

			case PARTICLETYPE_RUSH:	// ラッシュパーティクル
				for (int nCntAppear = RESET_DATA; nCntAppear < MAX_RUSH; nCntAppear++)
				{
					move.x = (sinf((float)(rand() % ANGLE_DOUBLE - MAX_ANGLE) / ANGLE_ADJUST) * (float)(rand() % MOVE_PARTICLE) / MOVE_ADJUST + MOVE_MIN) * SPEED_EXPLOSION;	// 移動量X
					move.y = (cosf((float)(rand() % ANGLE_DOUBLE - MAX_ANGLE) / ANGLE_ADJUST) * (float)(rand() % MOVE_PARTICLE) / MOVE_ADJUST + MOVE_MIN) * SPEED_EXPLOSION;	// 移動量Y
					move.z = (cosf((float)(rand() % ANGLE_DOUBLE - MAX_ANGLE) / ANGLE_ADJUST) * (float)(rand() % MOVE_PARTICLE) / MOVE_ADJUST + MOVE_MIN) * SPEED_EXPLOSION;	// 移動量Z
					col = D3DXCOLOR(RAND_COLOR, RAND_COLOR, RAND_COLOR, 1.0f);
					fRadius = SIZE_GRAVITY;
					nLife = ELIFE_GRAVITY;
					pos = g_aParticle[nCntParticle].pos;	// 発生位置
					SetEffect(pos, move, col, EFFECTTYPE_GRAVITY, 0.0f, nLife, fRadius);
				}
			}
			
			g_aParticle[nCntParticle].nLife--;
		}
		if (g_aParticle[nCntParticle].nLife <= RESET_DATA)
		{
			g_aParticle[nCntParticle].bUse = false;
		}
	}
}

//======================================================================================
// パーティクルの描画処理
//======================================================================================
void DrawParticle(void)
{

}

//======================================================================================
// パーティクルの設定
//======================================================================================
void SetParticle(PARTICLETYPE type, D3DXVECTOR3 pos, D3DXCOLOR col, int nLife)
{
	for (int nCntParticle = RESET_DATA; nCntParticle < MAX_PARTICLE; nCntParticle++)
	{
		if (g_aParticle[nCntParticle].bUse == false)
		{
			g_aParticle[nCntParticle].type = type;
			g_aParticle[nCntParticle].pos = pos;
			g_aParticle[nCntParticle].col = col;
			g_aParticle[nCntParticle].nLife = nLife;
			g_aParticle[nCntParticle].bUse = true;
			break;
		}
	}
}

//======================================================================================
// パーティクルの情報を取得
//======================================================================================
Particle *GetParticle(void)
{
	return &g_aParticle[RESET_DATA];
}
