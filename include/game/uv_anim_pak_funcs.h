#ifndef GAME_UV_ANIM_PAK_FUNCS_H
#define GAME_UV_ANIM_PAK_FUNCS_H

struct Model;
struct UvAnimPak;

extern "C" {
UvAnimPak *UvAnimPak_AddRef(UvAnimPak *uvAnimPak);
void *UvAnimPak_Load(const char *name, unsigned char pooled);
int UvAnimPak_Play(void *t, Model *x, int id, float f);
void UvAnimPak_Release(UvAnimPak *uvAnimPak);
}

#endif
