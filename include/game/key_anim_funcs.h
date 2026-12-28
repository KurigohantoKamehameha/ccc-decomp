#ifndef GAME_KEY_ANIM_FUNCS_H
#define GAME_KEY_ANIM_FUNCS_H

typedef struct FloatKey FloatKey;
typedef struct KeyAnim KeyAnim;

#ifdef __cplusplus
extern "C" {
#endif
FloatKey *KeyAnim_Advance(KeyAnim *keyAnim, void *keys, unsigned char stride, float dt);
FloatKey *KeyAnim_AdvanceStep(KeyAnim *keyAnim, void *keys, unsigned char stride, float dt);
void KeyAnim_CheckKeys(KeyAnim *keyAnim, int keys, unsigned char stride);
void KeyAnim_Clear(KeyAnim *keyAnim);
int KeyAnim_GetKey(int keys, int stride, int index);
float KeyAnim_GetRatio(KeyAnim *keyAnim, void *keys, unsigned char stride);
void KeyAnim_GetSplineKeys(int keyAnim, unsigned int keys, unsigned char stride, unsigned int *out0, unsigned int *out1, unsigned int *out2, unsigned int *out3);
int KeyAnim_IsActive(KeyAnim *keyAnim);
int KeyAnim_IsConstant(KeyAnim *keyAnim);
int KeyAnim_IsNewKey(KeyAnim *keyAnim);
int KeyAnim_IsFlag4(KeyAnim *keyAnim);
#ifdef __cplusplus
}
#endif

#endif
