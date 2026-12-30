#ifndef GAME_SG_CHARA_FUNCS_H
#define GAME_SG_CHARA_FUNCS_H

typedef struct Sg Sg;

#ifdef __cplusplus
extern "C" {
#endif
void *SgChara_MakeBinPath(Sg *sg, int index);
void *SgChara_MakeDatPath(Sg *sg, int index);
void *SgChara_MakeMobPath(Sg *sg, int index);
void *SgChara_MakeText1Path(Sg *sg, int index);
void *SgChara_MakeText2Path(Sg *sg, int index);
void *SgChara_MakeText3Path(Sg *sg, int index);
void *SgChara_MakeText4Path(Sg *sg, int index);
void *SgChara_MakeTextExPath(Sg *sg, int index);
void *SgChara_MakeTxbPath(Sg *sg, int index);
#ifdef __cplusplus
}
#endif

#endif
