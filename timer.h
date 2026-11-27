//========================================================
// 
// 3Dアクションゲーム_MASTER KEY[timer.h]
// 
//========================================================
#ifndef _TIMER_H_
#define	_TIMER_H_
#include "main.h"

// タイマーの状態
typedef enum
{
	TIMER_NONE = RESET_DATA,	// 何もしていない状態
	TIMER_OPERATION,			// タイマーが稼働している
	TIMER_STOP,					// タイマーが停止している
	TIMER_MAX
}TIMER;

// マクロ定義

// プロトタイプ宣言
void InitTimer(void);
void UninitTimer(void);
void UpdateTimer(void);
void DrawTimer(void);
void SetTimer(TIMER timer);
TIMER GetTimer(void);
int GetNowTime(void);
void AddTime(int nTime);

#endif

