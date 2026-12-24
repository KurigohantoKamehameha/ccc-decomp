#ifndef GAME_SG_CHARA_FUNCS_H
#define GAME_SG_CHARA_FUNCS_H

typedef struct Sg Sg;

#ifdef __cplusplus
extern "C" {
#endif
void *SgChara_MakeBinPath(Sg *sg, int arg1);
void *SgChara_MakeDatPath(Sg *sg, int arg1);
void *SgChara_MakeMobPath(Sg *sg, int arg1);
void *SgChara_MakeText1Path(Sg *sg, int arg1);
void *SgChara_MakeText2Path(Sg *sg, int arg1);
void *SgChara_MakeText3Path(Sg *sg, int arg1);
void *SgChara_MakeText4Path(Sg *sg, int arg1);
void *SgChara_MakeTextExPath(Sg *sg, int p1);
void *SgChara_MakeTxbPath(Sg *sg, int arg1);
#ifdef __cplusplus
}
#endif

#endif
