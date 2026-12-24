#ifndef GAME_CHARA_ROTATION_LIST_FUNCS_H
#define GAME_CHARA_ROTATION_LIST_FUNCS_H

struct CharaRotationList;

extern "C" {
void CharaRotationList_Clear(void *p0Arg);
void *CharaRotationList_Ctor(CharaRotationList *list);
void CharaRotationList_Dtor(CharaRotationList *list, int f);
int CharaRotationList_ReturnTrue(void);
}

#endif
