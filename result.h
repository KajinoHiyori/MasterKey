//========================================================
// 
// 3Dアクションゲーム_MASTER KEY[result.h]
// 
//========================================================
#ifndef _RESULT_H_
#define	_RESULT_H_

// リザルトの種類
typedef enum
{
	RESULTTYPE_GAMEOVER = 0,	// ゲームオーバー
	RESULTTYPE_CLEAR,			// クリア
	RESULTTYPE_MAX
}RESULTTYPE;

// プロトタイプ宣言
void InitResult(void);
void UninitResult(void);
void UpdateResult(void);
void DrawResult(void);
void ClearEffect(void);
void OverEffect(void);
void ClearDecoration(void);
void OverDecoration(void);
#endif
