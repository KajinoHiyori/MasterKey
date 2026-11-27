//========================================================
// 
// 3Dアクションゲーム_MASTER KEY[ranking_num.h]
// 
//========================================================
#ifndef _RANKING_NUM_H_
#define	_RANKING_NUM_H_

// ランキングの上端
#define RANKING_ABOVE	(150.0f)	// ランキングの上端
#define RANKING_LEFT	(350.0f)	// ランキングの左端
#define RANKING_SPACE	(100.0f)	// ランキング間の空白

// プロトタイプ宣言
void InitRankingNum(void);
void UnInitRankingNum(void);
void UpdateRankingNum(void);
void DrawRankingNum(void);
void SetRankingNum(void);
void GetScore(int nScore);
void SortScore(void);
void SaveFile(void);
void LoadFile(void);

#endif