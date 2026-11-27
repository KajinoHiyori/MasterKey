//========================================================
// 
// 3Dアクションゲーム_MASTER KEY[debugproc.h]
// 
//========================================================
#ifndef _DEBUG_PROC_H_
#define	_DEBUG_PROC_H_

// プロトタイプ宣言
void InitDebugProc(void);
void UninitDebugProc(void);
void UpdateDebugProc(void);
void DrawDebugProc(void);
void PrintDebugProc(const char* fmt, ...);

#endif