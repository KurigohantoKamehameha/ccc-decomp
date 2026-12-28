#ifndef GAME_UV_ANIM_PAK_FUNCS_H
#define GAME_UV_ANIM_PAK_FUNCS_H

typedef struct Model Model;
typedef struct UvAnimPak UvAnimPak;

#ifdef __cplusplus
extern "C" {
#endif
UvAnimPak *UvAnimPak_AddRef(UvAnimPak *uvAnimPak);
void *UvAnimPak_Load(const char *name, unsigned char pooled);
int UvAnimPak_Play(void *pak, Model *model, int id, float time);
void UvAnimPak_Release(UvAnimPak *uvAnimPak);
#ifdef __cplusplus
}
#endif

#endif
