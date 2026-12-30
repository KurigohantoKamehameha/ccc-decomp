#ifndef GAME_CHARA_PARAM_FUNCS_H
#define GAME_CHARA_PARAM_FUNCS_H

typedef struct CharaParamView CharaParamView;

#ifdef __cplusplus
extern "C" {
#endif
int CharaParam_FindIndex(int id);
int CharaParam_GetId(int id);
void CharaParam_SetLevel(int level, int servantParam, CharaParamView *s);
#ifdef __cplusplus
}
#endif

#endif
