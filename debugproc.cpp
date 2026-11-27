//======================================================================================
// 
// 3Dアクションゲーム_MASTER KEY[debugproc.cpp]
//
//======================================================================================
#include "main.h"
#include "debugproc.h"
#include "input.h"
#include "camera.h"
#include "light.h"
#include "player.h"
#include "effect.h"
#include "shadow.h"

// グローバル変数
LPD3DXFONT g_pFont = NULL;	// フォントへのポインタ
char g_aStrDebug[4096];		// 画面に表示する文字列を格納
bool g_bDebug = true;

//======================================================================================
// デバッグ表示の初期化処理
//======================================================================================
void InitDebugProc(void)
{
	LPDIRECT3DDEVICE9 pDevice = GetDevice();	// デバイスの取得

	// デバッグ表示用のフォントの生成
	D3DXCreateFont(pDevice, 18, 0, 0, 0, FALSE, SHIFTJIS_CHARSET,
		OUT_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH,
		"Terminal", &g_pFont);

	// デバッグ情報バッファのクリア
	memset(&g_aStrDebug[RESET_DATA], RESET_DATA, sizeof g_aStrDebug);
}

//======================================================================================
// デバッグ表示の終了処理
//======================================================================================
void UninitDebugProc(void)
{
	// デバッグ用のフォントの破棄
	if (g_pFont != NULL)
	{
		g_pFont->Release();
		g_pFont = NULL;
	}
}

//======================================================================================
// デバッグ表示の更新処理
//======================================================================================
void UpdateDebugProc(void)
{

}

//======================================================================================
// デバッグ表示の描画処理
//======================================================================================
void DrawDebugProc(void)
{
	char aStr[2048];
	RECT rect = { 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT };

	if (GetKeyboardTrigger(DIK_F1) == true)
	{
		g_bDebug = g_bDebug ^ XOR_ONE;	// 表示非表示の切り替え
	}
	if (g_bDebug == true)
	{
#ifdef _DEBUG
		// テキストの描画
		g_pFont->DrawText(NULL, &g_aStrDebug[0], -1, &rect, DT_LEFT, D3DCOLOR_RGBA(255, 255, 255, 255));
		sprintf(&aStr[RESET_DATA],
			"====================\n操作方法\n====================\n\n<<全体操作>>\nフレームの表示切替  F\nポーズ  P\n地面の表示切替  H\n壁の表示切替  K\nカメラの操作方法の切り替え  V[キーボード操作]\n\n<<カメラ操作>>\n平行移動  ↑/↓/←/→\n視点移動  Z/C/Y/N\n注視点移動  E/U/T/B\nリセット  BACK SPACE\n\n<<モデル操作>>\n前後移動  W/S\n左右移動  A/D\n上下移動  I/K\nモデル/カメラ位置のリセット  ENTER\n\n<<弾の設定>>\n発射  SPACE\n速度変更  J/L\n\n<<パーティクルの発射>>\n爆発(重力なし)  0\n爆発(重力あり)  1\nゲームからの遷移  TAB\n\n<<モーション>>\nF1  待機\nF2  移動\nF3  アクション\nF4  ジャンプ\nF5  着地");
		// テキストの描画
		g_pFont->DrawText(NULL, &aStr[0], -1, &rect, DT_RIGHT, D3DCOLOR_RGBA(255, 255, 255, 255));
#endif
	}

	// デバッグ情報バッファのクリア
	memset(&aStr[RESET_DATA], RESET_DATA, sizeof aStr);
	memset(&g_aStrDebug[RESET_DATA], RESET_DATA, sizeof g_aStrDebug);
}

//======================================================================================
// デバッグ情報を登録
//======================================================================================
void PrintDebugProc(const char* fmt, ...)
{
	// fmtはフォーマットのこと。printfなどでは""で囲まれた範囲のことを指定している
	char aStr[256] = {};	// 文字列を格納

	va_list args;			// va_list ...va_start, va_arg, va_end, va_copyで使用される情報を保存
	va_start(args, fmt);	// va_start...可変長引数関数の引数にアクセスできるようにする
							// va_arg  ...可変長引数関数の次の引数にアクセス
							// va_copy ...可変長引数関数の引数をコピー
							// va_end  ...可変長引数関数の引数の巡回を終了

	for (const char* pointa = fmt; *pointa != '\0'; pointa++)
	{
		switch (*pointa)
		{
		case 'd':	// int型の場合
			sprintf(&aStr[RESET_DATA], "%d", va_arg(args, int));
			strcat(&g_aStrDebug[RESET_DATA], &aStr[RESET_DATA]);
			break;

		case 'f':	// float型の場合
			sprintf(&aStr[RESET_DATA], "%f", va_arg(args, double));
			strcat(&g_aStrDebug[RESET_DATA], &aStr[RESET_DATA]);

			break;

		case 'c':	// char型の場合
			sprintf(&aStr[RESET_DATA], "%c", va_arg(args, char));
			strcat(&g_aStrDebug[RESET_DATA], &aStr[RESET_DATA]);

			break;

		case 's':	// 文字列の場合
			sprintf(&aStr[RESET_DATA], "%s", va_arg(args, const char*));
			strcat(&g_aStrDebug[RESET_DATA], &aStr[RESET_DATA]);
			break;

		case ' ':	//  の場合
			sprintf(&aStr[RESET_DATA], "%s", " ");
			strcat(&g_aStrDebug[RESET_DATA], &aStr[RESET_DATA]);
			break;

		case ':':	// :の場合
			sprintf(&aStr[RESET_DATA], "%s", ":");
			strcat(&g_aStrDebug[RESET_DATA], &aStr[RESET_DATA]);
			break;

		case '(':	// :の場合
			sprintf(&aStr[RESET_DATA], "%s", "(");
			strcat(&g_aStrDebug[RESET_DATA], &aStr[RESET_DATA]);
			break;

		case ')':	// :の場合
			sprintf(&aStr[RESET_DATA], "%s", ")");
			strcat(&g_aStrDebug[RESET_DATA], &aStr[RESET_DATA]);
			break;

		default:

			break;
		}

	}
	va_end(args);

	strcat(&g_aStrDebug[RESET_DATA], "\n");
}