#ifndef GAME_CHARA_ANIM_PAKS_FUNCS_H
#define GAME_CHARA_ANIM_PAKS_FUNCS_H

typedef struct CharaAnimPaks CharaAnimPaks;
typedef struct MaterialAnim MaterialAnim;

#ifdef __cplusplus
extern "C" {
#endif
CharaAnimPaks *CharaAnimPaks_Ctor(CharaAnimPaks *paks);
void CharaAnimPaks_Delete(void *p);
void CharaAnimPaks_Dtor(CharaAnimPaks *charaAnimPaks, int p1);
MaterialAnim *CharaAnimPaks_Find(CharaAnimPaks *paks, int id);
int CharaAnimPaks_GetCount(CharaAnimPaks *paks);
void CharaAnimPaks_Load(CharaAnimPaks *charaAnimPaks, void *ar, unsigned char pooled);
void *CharaAnimPaks_New(int size);
void CharaAnimPaks_Release(CharaAnimPaks *paks);
void CharaAnimPaks_Trap(void);
void CharaAnimPaks_UpdateStub(CharaAnimPaks *charaAnimPaks);
#ifdef __cplusplus
}
#endif

#endif
