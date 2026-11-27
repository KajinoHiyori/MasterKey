//========================================================
// 
// 3Dアクションゲーム_MASTER KEY[score.h]
// 
//========================================================
#ifndef _SCORE_H_
#define	_SCORE_H_

// マクロ定義

// プロトタイプ宣言
void InitScore(void);
void UninitScore(void);
void UpdateScore(void);
void DrawScore(void);
void SetScore(int nScore);
void AddScore(int nValue);
void ResetScore(void);

#endif