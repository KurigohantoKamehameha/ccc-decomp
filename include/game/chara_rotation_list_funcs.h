#ifndef GAME_CHARA_ROTATION_LIST_FUNCS_H
#define GAME_CHARA_ROTATION_LIST_FUNCS_H

typedef struct CharaRotationList CharaRotationList;

#ifdef __cplusplus
extern "C" {
#endif
void CharaRotationList_Clear(void *p0Arg);
void *CharaRotationList_Ctor(CharaRotationList *list);
void CharaRotationList_Dtor(CharaRotationList *list, int f);
int CharaRotationList_ReturnTrue(void);
#ifdef __cplusplus
}
#endif

#endif
