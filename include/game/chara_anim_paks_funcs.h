#ifndef GAME_CHARA_ANIM_PAKS_FUNCS_H
#define GAME_CHARA_ANIM_PAKS_FUNCS_H

struct CharaAnimPaks;

extern "C" {
CharaAnimPaks *CharaAnimPaks_Ctor(CharaAnimPaks *paks);
void CharaAnimPaks_Delete(void *p);
void CharaAnimPaks_Dtor(CharaAnimPaks *charaAnimPaks, int p1);
int CharaAnimPaks_GetCount(CharaAnimPaks *paks);
int CharaAnimPaks_New(int p0);
void CharaAnimPaks_Release(CharaAnimPaks *paks);
void CharaAnimPaks_Trap(void);
void CharaAnimPaks_UpdateStub(CharaAnimPaks *charaAnimPaks);
}

#endif
