#ifndef GAME_KEY_ANIM_FUNCS_H
#define GAME_KEY_ANIM_FUNCS_H

typedef struct FloatKey FloatKey;
typedef struct KeyAnim KeyAnim;

#ifdef __cplusplus
extern "C" {
#endif
FloatKey *KeyAnim_Advance(KeyAnim *keyAnim, void *p1, unsigned char p2, float dt);
FloatKey *KeyAnim_AdvanceStep(KeyAnim *keyAnim, void *p1, unsigned char p2, float dt);
void KeyAnim_CheckKeys(KeyAnim *keyAnim, int a, unsigned char b);
void KeyAnim_Clear(KeyAnim *keyAnim);
int KeyAnim_GetKey(int p0, int p1, int p2);
float KeyAnim_GetRatio(KeyAnim *keyAnim, void *p1, unsigned char p2);
void KeyAnim_GetSplineKeys(int param_1, unsigned int param_2, unsigned char param_3, unsigned int *param_4, unsigned int *param_5, unsigned int *param_6, unsigned int *param_7);
int KeyAnim_IsActive(KeyAnim *keyAnim);
int KeyAnim_IsConstant(KeyAnim *keyAnim);
int KeyAnim_IsFlag2(KeyAnim *keyAnim);
int KeyAnim_IsFlag4(KeyAnim *keyAnim);
#ifdef __cplusplus
}
#endif

#endif
