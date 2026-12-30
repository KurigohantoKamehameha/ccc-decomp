#ifndef GAME_CHARA_ROTATION_LIST_FUNCS_H
#define GAME_CHARA_ROTATION_LIST_FUNCS_H

typedef struct CharaRotationList CharaRotationList;
typedef struct Part Part;
typedef struct RotationList RotationList;

#ifdef __cplusplus
extern "C" {
#endif
void CharaRotationList_Clear(CharaRotationList *list);
void *CharaRotationList_Ctor(CharaRotationList *list);
void CharaRotationList_Dtor(CharaRotationList *list, int f);
int CharaRotationList_ReturnTrue(void);
void CharaRotationList_UpdatePart(RotationList *list, int index, Part *part, int flags, void *output);
#ifdef __cplusplus
}
#endif

#endif
