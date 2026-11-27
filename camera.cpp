//======================================================================================
// 
// 3Dアクションゲーム_MASTER KEY[camera.cpp]
//
//======================================================================================
#include "camera.h"
#include "player.h"
#include "big_player.h"
#include "tutorialwall.h"
#include "calculation.h"
#include "goal.h"
#include "input.h"
#include "game.h"
#include "debugproc.h"
#include "sound.h"

// マクロ定義
#define CAMERA_CLOSEST	(60.0f)			// カメラとの距離がこれ以上近い場合、描画を行わない
#define CAMERA_FARTHEST	(10000.0f)		// カメラとの距離がこれ以上遠い場合、描画を行わない
#define MAX_R			(350.0f)		// 注視点Yの制限
#define MAX_V			(600.0f)		// 視点Yの制限
#define MOVE			(1.5f)			// 移動量
#define ROTATE			(0.025f)		// 回転量
#define ROTATE_TITLE	(0.002f)		// タイトルの回転量
#define ROTATE_GAME		(0.002f)		// ゲーム中の自動回転
#define DISTANCE		(500.0f)		// 視点と注視点の距離
#define FORWARD			(50.0f)			// プレイヤーの少し前に注視点置く
#define CORRECTION		(0.05f)			// カメラの位置補正
#define CORRECTION_ROT	(0.035f)		// カメラの回り込み補正
#define SPEED			(1.0f)			// 停止カメラになる速度の基準
#define CAMERA_ROLL		(120)			// カメラの回り込み間隔
#define CAMERA_ROLL_MIN	(0)				// カメラの回り込み間隔(最小)
#define CAMERA_ROLL_MAX	(360)			// カメラの回り込み間隔(最大)
#define ROTATE_ADD		(D3DX_PI / 2)	// カメラの方向制限(回転)
#define UP_DOWN			(200.0f)		// カメラの方向制限(高度)

#define CAMERA_POS		(D3DXVECTOR3(0.0f, 200.0f, -g_camera.fDistance))	// カメラの位置
#define DEFAULT			(D3DXVECTOR3(0.0f, 0.0f, 0.0f))			// デフォルトの座標値
#define VEC_U			(D3DXVECTOR3(0.0f, 1.0f, 0.0f))			// カメラの向き

// グローバル変数
Camera g_camera;	// カメラの情報
int g_nCntCameraRoll;	// カメラの回り込み間隔を設定
bool g_bRotate;	// カメラの回転方向を指定[true + : false -]

//======================================================================================
// カメラの初期化処理
//======================================================================================
void InitCamera(void)
{
	g_camera.fDistance			= DISTANCE;
	g_camera.fDistanceDest		= DISTANCE;
	g_camera.fDistanceDefault	= DISTANCE;
	g_camera.posV				= CAMERA_POS;
	g_camera.posVDest			= CAMERA_POS;
	g_camera.posVDefault		= CAMERA_POS;
	g_camera.posR				= DEFAULT;
	g_camera.posRDest			= DEFAULT;
	g_camera.posRDefault		= DEFAULT;
	g_camera.vecU				= VEC_U;
	g_camera.rot				= DEFAULT;
	g_camera.rotDest			= DEFAULT;
	g_nCntCameraRoll			= CAMERA_ROLL;
	g_bRotate = true;
}

//======================================================================================
// カメラの終了処理
//======================================================================================
void UninitCamera(void)
{

}

//======================================================================================
// カメラの更新処理
//======================================================================================
void UpdateCamera(void)
{
	MODE mode = GetMode();
	float fRotDiff = 0.0f;
	ENDING ending = GetEnding();
	TutorialWall* pTutorialWall = GetTutorialWall();


	// カメラの管理(追従)
#if 0
	if (g_bCameraType == true)
	{
		Player* pPlayer = GetPlayer();

		// カメラの回り込み間隔を設定
		if (GetKeyboardPress(DIK_LEFTARROW) == true)	// 回り込み間隔を短くする
		{
			g_nCntCameraRoll--;
			if (g_nCntCameraRoll <= CAMERA_ROLL_MIN)
			{
				g_nCntCameraRoll = CAMERA_ROLL_MIN;
			}
		}
		else if (GetKeyboardPress(DIK_RIGHTARROW) == true)	// 回り込み間隔を長くする
		{
			g_nCntCameraRoll++;
			if (g_nCntCameraRoll >= CAMERA_ROLL_MAX)
			{
				g_nCntCameraRoll = CAMERA_ROLL_MAX;
			}
		}

		// 目的の注視点を設定
		g_camera.posRDest = pPlayer->pos;
		g_camera.rotDest = pPlayer->rot;
		g_camera.rotDest.y = pPlayer->rot.y - D3DX_PI;
		if (g_camera.rotDest.y > D3DX_PI)
		{
			g_camera.rotDest.y -= D3DX_PI * 2;
		}
		if (g_camera.rotDest.y < -D3DX_PI)
		{
			g_camera.rotDest.y += D3DX_PI * 2;
		}

		g_camera.posRDest.x -= sinf(pPlayer->rot.y) * FORWARD;
		g_camera.posRDest.z -= cosf(pPlayer->rot.y) * FORWARD;

		// 目的の視点を設定
		g_camera.posVDest.x = g_camera.posRDest.x - sinf(g_camera.rot.y) * g_camera.fDistance;
		g_camera.posVDest.z = g_camera.posRDest.z - cosf(g_camera.rot.y) * g_camera.fDistance;

		if (pPlayer->nCntInput <= g_nCntCameraRoll)	// 自動追尾カメラ
		{
			// 注視点の補正(X)
			if (pPlayer->move.x >= SPEED)
			{
				g_camera.posR.x += (g_camera.posRDest.x - g_camera.posR.x) * CORRECTION * pPlayer->move.x;
			}
			else if (pPlayer->move.x <= -SPEED)
			{
				g_camera.posR.x -= (g_camera.posRDest.x - g_camera.posR.x) * CORRECTION * pPlayer->move.x;
			}
			else
			{
				g_camera.posR.x += (g_camera.posRDest.x - g_camera.posR.x) * CORRECTION;
			}

			// 注視点の補正(Z)
			if (pPlayer->move.z >= SPEED)
			{
				g_camera.posR.z += (g_camera.posRDest.z - g_camera.posR.z) * CORRECTION * pPlayer->move.z;
			}
			else if (pPlayer->move.z <= -SPEED)
			{
				g_camera.posR.z -= (g_camera.posRDest.z - g_camera.posR.z) * CORRECTION * pPlayer->move.z;
			}
			else
			{
				g_camera.posR.z += (g_camera.posRDest.z - g_camera.posR.z) * CORRECTION;
			}
		}
		else
		{
			g_camera.rot.y += (g_camera.rotDest.y - g_camera.rot.y) * CORRECTION_ROT;
		}
#if 0
		// 注視点の補正(Y)
		if (pPlayer->move.y >= SPEED)
		{
			g_camera.posR.y += (g_camera.posRDest.y - g_camera.posR.y) * CORRECTION * pPlayer->move.y;
		}
		else if (pPlayer->move.y <= -SPEED)
		{
			g_camera.posR.y -= (g_camera.posRDest.y - g_camera.posR.y) * CORRECTION * pPlayer->move.y;
		}
		else
		{
			g_camera.posR.y += (g_camera.posRDest.y - g_camera.posR.y) * CORRECTION;
		}
#endif
		// 視点の補正
		g_camera.posV.x = g_camera.posR.x - sinf(g_camera.rot.y) * g_camera.fDistance;
		g_camera.posV.z = g_camera.posR.z - cosf(g_camera.rot.y) * g_camera.fDistance;
	}
#endif

	// カメラの管理(キーボード)
	// 平行移動
#if 0
		if (GetKeyboardPress(DIK_LEFTARROW) == true)	// 右に移動
		{
			if (GetKeyboardPress(DIK_UPARROW) == true)	// 奥に移動
			{
				g_camera.posV.x -= cosf(g_camera.rot.y + D3DX_PI / 4) * MOVE;
				g_camera.posV.z += sinf(g_camera.rot.y + D3DX_PI / 4) * MOVE;

				g_camera.posR.x -= cosf(g_camera.rot.y + D3DX_PI / 4) * MOVE;
				g_camera.posR.z += sinf(g_camera.rot.y + D3DX_PI / 4) * MOVE;
			}
			else if (GetKeyboardPress(DIK_DOWNARROW) == true)	// 手前に移動
			{
				g_camera.posV.x -= cosf(g_camera.rot.y - D3DX_PI / 4) * MOVE;
				g_camera.posV.z += sinf(g_camera.rot.y - D3DX_PI / 4) * MOVE;

				g_camera.posR.x -= cosf(g_camera.rot.y - D3DX_PI / 4) * MOVE;
				g_camera.posR.z += sinf(g_camera.rot.y - D3DX_PI / 4) * MOVE;
			}
			else
			{
				g_camera.posV.x -= cosf(g_camera.rot.y) * MOVE;
				g_camera.posV.z += sinf(g_camera.rot.y) * MOVE;

				g_camera.posR.x -= cosf(g_camera.rot.y) * MOVE;
				g_camera.posR.z += sinf(g_camera.rot.y) * MOVE;
			}
		}
		else if (GetKeyboardPress(DIK_RIGHTARROW) == true)	// 左に移動
		{
			if (GetKeyboardPress(DIK_UPARROW) == true)	// 奥に移動
			{
				g_camera.posV.x += cosf(g_camera.rot.y - D3DX_PI / 4) * MOVE;
				g_camera.posV.z -= sinf(g_camera.rot.y - D3DX_PI / 4) * MOVE;

				g_camera.posR.x += cosf(g_camera.rot.y - D3DX_PI / 4) * MOVE;
				g_camera.posR.z -= sinf(g_camera.rot.y - D3DX_PI / 4) * MOVE;
			}
			else if (GetKeyboardPress(DIK_DOWNARROW) == true)	// 手前に移動
			{
				g_camera.posV.x += cosf(g_camera.rot.y + D3DX_PI / 4) * MOVE;
				g_camera.posV.z -= sinf(g_camera.rot.y + D3DX_PI / 4) * MOVE;

				g_camera.posR.x += cosf(g_camera.rot.y + D3DX_PI / 4) * MOVE;
				g_camera.posR.z -= sinf(g_camera.rot.y + D3DX_PI / 4) * MOVE;
			}
			else
			{
				g_camera.posV.x += cosf(g_camera.rot.y) * MOVE;
				g_camera.posV.z -= sinf(g_camera.rot.y) * MOVE;

				g_camera.posR.x += cosf(g_camera.rot.y) * MOVE;
				g_camera.posR.z -= sinf(g_camera.rot.y) * MOVE;
			}
		}
		else if (GetKeyboardPress(DIK_UPARROW) == true)	// 奥に移動
		{
			g_camera.posV.x += sinf(g_camera.rot.y) * MOVE;
			g_camera.posV.z += cosf(g_camera.rot.y) * MOVE;

			g_camera.posR.x += sinf(g_camera.rot.y) * MOVE;
			g_camera.posR.z += cosf(g_camera.rot.y) * MOVE;
		}
		else if (GetKeyboardPress(DIK_DOWNARROW) == true)	// 手前に移動
		{
			g_camera.posV.x -= sinf(g_camera.rot.y) * MOVE;
			g_camera.posV.z -= cosf(g_camera.rot.y) * MOVE;

			g_camera.posR.x -= sinf(g_camera.rot.y) * MOVE;
			g_camera.posR.z -= cosf(g_camera.rot.y) * MOVE;
		}
#endif

	// 視点の起点としたカメラ移動(首振り)
#if 0
		if (GetKeyboardPress(DIK_E) == true)
		{
			g_camera.rot.y += ROTATE;
			if (g_camera.rot.y > D3DX_PI)
			{
				g_camera.rot.y -= D3DX_PI * 2;
			}
			if (g_camera.rot.y < -D3DX_PI)
			{
				g_camera.rot.y += D3DX_PI * 2;
			}
			g_camera.posR.x = g_camera.posV.x + sinf(g_camera.rot.y) * g_camera.fDistance;
			g_camera.posR.z = g_camera.posV.z + cosf(g_camera.rot.y) * g_camera.fDistance;
		}
		else if (GetKeyboardPress(DIK_Q) == true)
		{
			g_camera.rot.y -= ROTATE;
			if (g_camera.rot.y > D3DX_PI)
			{
				g_camera.rot.y -= D3DX_PI * 2;
			}
			if (g_camera.rot.y < -D3DX_PI)
			{
				g_camera.rot.y += D3DX_PI * 2;
			}
			g_camera.posR.x = g_camera.posV.x + sinf(g_camera.rot.y) * g_camera.fDistance;
			g_camera.posR.z = g_camera.posV.z + cosf(g_camera.rot.y) * g_camera.fDistance;
		}
		if (GetKeyboardPress(DIK_T) == true)	// アオリ
		{
			g_camera.posR.y += ROTATE * g_camera.fDistance;
			if (g_camera.posR.y >= MAX_R)
			{
				g_camera.posR.y = MAX_R;
			}
		}
		else if (GetKeyboardPress(DIK_B) == true)	// フカン
		{
			g_camera.posR.y -= ROTATE * g_camera.fDistance;
			if (g_camera.posR.y <= -MAX_R)
			{
				g_camera.posR.y = -MAX_R;
			}
		}
#endif

	if (mode == MODE_TITLE || (ending == ENDING_FAILD && mode == MODE_RESULT))
	{
		// プレイヤーの周りをカメラが旋回
		g_camera.rotDest.y += ROTATE_TITLE;
		g_camera.rotDest.y = AngleCorrection(g_camera.rotDest.y);

		// 角度の更新
		fRotDiff = g_camera.rotDest.y - g_camera.rot.y;
		fRotDiff = AngleCorrection(fRotDiff);
		g_camera.rot.y += fRotDiff * 0.1f;
		g_camera.rot.y = AngleCorrection(g_camera.rot.y);

		// 視点の更新
		g_camera.posV.x = g_camera.posR.x - sinf(g_camera.rot.y) * g_camera.fDistance;
		g_camera.posV.z = g_camera.posR.z - cosf(g_camera.rot.y) * g_camera.fDistance;
	}
	else if (mode == MODE_GAME || mode == MODE_TUTORIAL)
	{
		// 注視点を中心としたカメラ移動
		Player* pPlayer = GetPlayer();
		BigPlayer* pBigPlayer = GetBigPlayer();
		Goal* pGoal = GetGoal();

		// プレイヤーがACTIONモーションに移行したとき、ズームする
		if (pPlayer->motionType == MOTIONTYPE_ACTION || GetKeyboardPress(DIK_Y) == true || GetJoypadPress(JOYKEY_Y) == true)
		{
			if (GetKeyboardTrigger(DIK_Y) == true || GetJoypadTrigger(JOYKEY_Y) == true)
			{
				PlaySound(SE_CAMERA);
			}

			if (pGoal->state == GOALSTATE_END)
			{
				g_camera.posRDest = D3DXVECTOR3(pBigPlayer->pos.x, pBigPlayer->pos.y + 20.0f, pBigPlayer->pos.z);
				g_camera.posVDest.y = pBigPlayer->pos.y;
			}
			else
			{
				g_camera.posRDest = D3DXVECTOR3(pPlayer->pos.x, pPlayer->pos.y + 20.0f, pPlayer->pos.z);
				g_camera.posVDest.y = pPlayer->pos.y;
			}
			g_camera.fDistanceDest = 150.0f;
			if (mode == MODE_TUTORIAL)
			{
				for (int nCntTutorialWall = RESET_DATA; nCntTutorialWall < MAX_TUTORIALWALL; nCntTutorialWall++, pTutorialWall++)
				{
					pTutorialWall->bUse = false;
				}
			}
			float fPosRDiffY = g_camera.posRDest.y - g_camera.posR.y;
			g_camera.posR.y += fPosRDiffY * 0.1f;
		}
		else
		{
			// プレイヤーの高度に合わせてカメラを軽く追従
			if ((pPlayer->bJump == false && pPlayer->bDisp == true))
			{
				g_camera.posRDest.y = pPlayer->pos.y;
				float fHeightDiff = g_camera.posRDest.y - g_camera.posR.y;
				g_camera.posR.y += fHeightDiff * 0.1f;
			}
			else if ((pBigPlayer->bJump == false && pBigPlayer->bDisp == true))
			{
				g_camera.posRDest.y = pBigPlayer->pos.y;
				float fHeightDiff = g_camera.posRDest.y - g_camera.posR.y;
				g_camera.posR.y += fHeightDiff * 0.1f;
			}

			// ゴール後は追尾する
			if (pGoal->state == GOALSTATE_END && pBigPlayer->bDisp == true)
			{
				g_camera.posRDest.x = pBigPlayer->pos.x;
				g_camera.posRDest.z = pBigPlayer->pos.z;
				g_camera.posVDest.y = g_camera.posVDefault.y;
			}
			else
			{
				g_camera.posRDest = g_camera.posRDefault;
				g_camera.posVDest.y = g_camera.posVDefault.y;
			}
			g_camera.fDistanceDest = g_camera.fDistanceDefault;
			if (mode == MODE_TUTORIAL)
			{
				for (int nCntTutorialWall = RESET_DATA; nCntTutorialWall < MAX_TUTORIALWALL; nCntTutorialWall++, pTutorialWall++)
				{
					pTutorialWall->bUse = true;
				}
			}
		}

		// 入力されている場合、自動回転を行わない
		if (GetKeyboardPress(DIK_Z) == true || GetKeyboardPress(DIK_Q) == true || GetJoypadRightStick(JOYKEY_RSTICK_RIGHT) == true || GetJoypadPress(JOYKEY_LB) == true ||	// 時計回り
			GetKeyboardPress(DIK_C) == true || GetKeyboardPress(DIK_E) == true || GetJoypadRightStick(JOYKEY_RSTICK_LEFT) == true || GetJoypadPress(JOYKEY_RB) == true)	// 反時計回り
		{
			// カメラの操作(制限なし)
#if 0
			// 時計回り
			if (GetKeyboardPress(DIK_Z) == true || GetJoypadRightStick(JOYKEY_RSTICK_RIGHT) == true)
			{
				g_camera.rotDest.y += ROTATE;
				g_bRotate = true;
			}

			// 反時計回り
			else if (GetKeyboardPress(DIK_C) == true || GetJoypadRightStick(JOYKEY_RSTICK_LEFT) == true)
			{
				g_camera.rotDest.y -= ROTATE;
				g_bRotate = false;
			}

			// 上昇
			if (GetKeyboardPress(DIK_Y) == true || GetJoypadRightStick(JOYKEY_RSTICK_DOWN) == true)
			{
				g_camera.posVDest.y += ROTATE * g_camera.fDistance;
				if (g_camera.posVDest.y >= MAX_V)
				{
					g_camera.posVDest.y = MAX_V;
				}
			}

			// 下降
			else if (GetKeyboardPress(DIK_N) == true || GetJoypadRightStick(JOYKEY_RSTICK_UP) == true)
			{
				g_camera.posVDest.y -= ROTATE * g_camera.fDistance;
				g_camera.posVDest.y -= ROTATE * g_camera.fDistance;
				if (g_camera.posVDest.y <= RESET_DATA)
				{
					g_camera.posVDest.y = RESET_DATA;
				}
			}
#endif	
			if (GetKeyboardTrigger(DIK_Z) == true || GetKeyboardTrigger(DIK_Q) == true || GetJoypadRightStickTrigger(JOYKEY_RSTICK_RIGHT) == true || GetJoypadTrigger(JOYKEY_LB) == true ||	// 時計回り
				GetKeyboardTrigger(DIK_C) == true || GetKeyboardTrigger(DIK_E) == true || GetJoypadRightStickTrigger(JOYKEY_RSTICK_LEFT) == true || GetJoypadTrigger(JOYKEY_RB) == true)	// 反時計回り
			{
				PlaySound(SE_CAMERA);
			}

			// カメラの操作(4方向)
			if (GetKeyboardTrigger(DIK_Z) == true || GetKeyboardTrigger(DIK_Q) == true || GetJoypadRightStickTrigger(JOYKEY_RSTICK_RIGHT) == true || GetJoypadTrigger(JOYKEY_LB) == true)		// 時計回り
			{
				g_camera.rotDest.y += ROTATE_ADD;
			}
			else if (GetKeyboardTrigger(DIK_C) == true || GetKeyboardTrigger(DIK_E) == true || GetJoypadRightStickTrigger(JOYKEY_RSTICK_LEFT) == true || GetJoypadTrigger(JOYKEY_RB) == true)	// 反時計回り
			{
				g_camera.rotDest.y -= ROTATE_ADD;
			}
			// カメラの操作(回り込み)
			else if (GetKeyboardPress(DIK_Z) == true || GetKeyboardPress(DIK_Q) == true || GetJoypadRightStick(JOYKEY_RSTICK_RIGHT) == true || GetJoypadPress(JOYKEY_LB) == true)			// 時計回り
			{
				g_camera.rot.y += ROTATE;
			}
			else if (GetKeyboardPress(DIK_C) == true || GetKeyboardPress(DIK_E) == true || GetJoypadRightStick(JOYKEY_RSTICK_LEFT) == true || GetJoypadPress(JOYKEY_RB) == true)			// 反時計回り
			{
				g_camera.rot.y -= ROTATE;
			}
			
			// カメラの高度変更(3段階)
#if 0
			if (GetKeyboardTrigger(DIK_Y) == true || GetJoypadRightStickTrigger(JOYKEY_RSTICK_DOWN) == true)		// 上昇
			{
				g_camera.posVDest.y += UP_DOWN;

			}
			else if (GetKeyboardTrigger(DIK_N) == true || GetJoypadRightStickTrigger(JOYKEY_RSTICK_UP) == true)		// 下降
			{
				g_camera.posVDest.y -= UP_DOWN;

			}
#endif
			// カメラの高度変更(回り込み)
#if 0
			else if (GetKeyboardPress(DIK_Y) == true || GetJoypadRightStick(JOYKEY_RSTICK_DOWN) == true)	// 上昇
			{
				g_camera.posV.y += ROTATE * g_camera.fDistance;
			}
			else if (GetKeyboardPress(DIK_N) == true || GetJoypadRightStick(JOYKEY_RSTICK_UP) == true)		// 下降
			{
				g_camera.posV.y -= ROTATE * g_camera.fDistance;
			}
#endif
		}
		else
		{
			// カメラの操作(制限なし自動回転)
#if 0
			if (g_bRotate == true)
			{
				g_camera.rotDest.y += ROTATE_GAME;
			}
			else
			{
				g_camera.rotDest.y -= ROTATE_GAME;
			}
			if (g_camera.rotDest.y > D3DX_PI)
			{
				g_camera.rotDest.y -= D3DX_PI * 2;
			}
			if (g_camera.rotDest.y < -D3DX_PI)
			{
				g_camera.rotDest.y += D3DX_PI * 2;
			}
#endif
		}

		if (GetKeyboardRelease(DIK_Y) == true || GetJoypadRelease(JOYKEY_Y) == true)
		{
			PlaySound(SE_CAMERA);
		}

		// 各種値の補正
		// 角度補正
		g_camera.rotDest.y = AngleCorrection(g_camera.rotDest.y);
		g_camera.rot.y = AngleCorrection(g_camera.rot.y);

		// 高度補正
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                       		if (g_camera.posVDest.y >= MAX_V)
		{
			g_camera.posVDest.y = MAX_V;
		}
		if (g_camera.posVDest.y <= RESET_DATA)
		{
			g_camera.posVDest.y = RESET_DATA;
		}
		if (g_camera.posV.y <= RESET_DATA)
		{
			g_camera.posV.y = RESET_DATA;
		}

		// 距離補正
		float fDistanceDiff = g_camera.fDistanceDest - g_camera.fDistance;
		g_camera.fDistance += fDistanceDiff * 0.1f;

		// 注視点の遷移
		float fPosRDiffX = g_camera.posRDest.x - g_camera.posR.x;
		g_camera.posR.x += fPosRDiffX * 0.1f;
		float fPosRDiffZ = g_camera.posRDest.z - g_camera.posR.z;
		g_camera.posR.z += fPosRDiffZ * 0.1f;
		float fPosDiff = g_camera.posVDest.y - g_camera.posV.y;
		g_camera.posV.y += fPosDiff * 0.1f;

		// 角度の補正
		fRotDiff = g_camera.rotDest.y - g_camera.rot.y;
		fRotDiff = AngleCorrection(fRotDiff);
		g_camera.rot.y += fRotDiff * 0.1f;
		g_camera.rot.y = AngleCorrection(g_camera.rot.y);

		// 視点の更新
		g_camera.posV.x = g_camera.posR.x - sinf(g_camera.rot.y) * g_camera.fDistance;
		g_camera.posV.z = g_camera.posR.z - cosf(g_camera.rot.y) * g_camera.fDistance;

#ifdef _DEBUG
		// backspaceキーでリセット
		if (GetKeyboardTrigger(DIK_BACKSPACE) == true)
		{
			g_camera.posVDest = CAMERA_POS;
			g_camera.posRDest = D3DXVECTOR3(0.0f, pPlayer->pos.y, 0.0f);
			g_camera.vecU = D3DXVECTOR3(0.0f, 1.0f, 0.0f);
			g_camera.rotDest = D3DXVECTOR3(0.0f, 0.0f, 0.0f);
		}
#endif
	}

	// カメラの情報を表示
	PrintDebugProc("%s : (%f, %f, %f)\n", "視点の座標  ", g_camera.posV.x, g_camera.posV.y, g_camera.posV.z);
	PrintDebugProc("%s : (%f, %f, %f)\n", "注視点の座標", g_camera.posR.x, g_camera.posR.y, g_camera.posR.z);
	PrintDebugProc("%s : %f\n", "カメラの角度", g_camera.rot.y);
	PrintDebugProc("%s : %f\n", "カメラの目的の角度", g_camera.rotDest.y);
}

//======================================================================================
// カメラの設定
//======================================================================================
void SetCamera(void)
{
	LPDIRECT3DDEVICE9 pDevice = GetDevice();	// デバイスの取得

	// プロジェクションマトリックスの初期化
	D3DXMatrixIdentity(&g_camera.mtxProjection);

	// プロジェクションマトリックスの作成
	D3DXMatrixPerspectiveFovLH(&g_camera.mtxProjection,
		D3DXToRadian(FOV_DEFAULT),					// 視野角
		(float)SCREEN_WIDTH / (float)SCREEN_HEIGHT,	// アスペクト比
		CAMERA_CLOSEST,								// カメラから描画できる距離(カメラに近い場合)
		CAMERA_FARTHEST);							// カメラから描画できる距離(カメラから離れている場合)

	// プロジェクションマトリックスの設定
	pDevice->SetTransform(D3DTS_PROJECTION, &g_camera.mtxProjection);

	// ビューマトリックスの初期化
	D3DXMatrixIdentity(&g_camera.mtxView);

	// ビューマトリックスを作成
	D3DXMatrixLookAtLH(&g_camera.mtxView,
						&g_camera.posV,		// 視点
						&g_camera.posR,		// 注視点
						&g_camera.vecU);	// 上方向ベクトル

	// ビューマトリックスの設定
	pDevice->SetTransform(D3DTS_VIEW, &g_camera.mtxView);
}

//======================================================================================
// カメラ情報を渡す
//======================================================================================
Camera* GetCamera(void)
{
	return &g_camera;
}

//======================================================================================
// カメラの回り込み間隔を渡す
//======================================================================================
int GetCameraRoll(void)
{
	return g_nCntCameraRoll;
}

//======================================================================================
// カメラの回り込み間隔を設定
//======================================================================================
void SetCameraRoll(int nCameraRoll)
{
	g_nCntCameraRoll = nCameraRoll;
}

