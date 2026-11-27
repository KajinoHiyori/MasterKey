//========================================================
// 
// 3Dアクションゲーム_MASTER KEY[game.h]
// 
//========================================================
#ifndef _GAME_H_
#define _GAME_H_
#include "main.h"

// マクロ定義
#define FADE_INTERVAL		(60)		// フェードに入るまでの余韻

// ゲームの状態
typedef enum
{
	GAMESTATE_NONE = RESET_DATA,	// 何もしていない状態
	GAMESTATE_NORMAL,				// 通常状態(ゲーム進行中)
	GAMESTATE_END,					// 終了状態
	GAMESTATE_MAX
}GAMESTATE;

// ゲームの終了状態
typedef enum
{
	ENDING_NONE = 0,	// 何もしていない状態
	ENDING_CLEAR,		// ゲームクリア
	ENDING_FAILD,		// ゲームオーバー
	ENDING_MAX
}ENDING;

// プロトタイプ宣言
void InitGame();
void UninitGame();
void UpdateGame();
void DrawGame();
void SetEnablePause(bool bPause);
void SetGameState(GAMESTATE state, int nCounter);
GAMESTATE GetGameState(void);
void SetStage(void);
ENDING GetEnding(void);

#endif

