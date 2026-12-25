#include "game/tex_bank.h"
#include "game/edram_funcs.h"
#include "game/libc_funcs.h"
#include "game/size_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/tex_bank_globals.h"
#include "game/tex_ref.h"
#include "game/texture.h"

extern "C" {
extern char TexRef_Ctor[];
extern int __vec_new(int, int, int, void *);
int TexPack_Load(...);
extern char D_089BE460[1];
}

void TexBank_SetSlot(int i, int v)
{
    if (i != -1 && i >= 0 && i < 0x400)
        g_TexBankSlots[i] = v;
}

TexBankEntry *TexBank_Get(int id)
{
    int k;
    if (id == -1 || id < 0 || id >= 0x400)
        return 0;
    k = g_TexBankSlots[id];
    if (k == -1) {
        int i;
        TexBankEntry *e;
        for (i = 0, e = g_TexBankEntries; i < 128; i++, e++) {
            if (e->id == id)
                return e;
        }
        return 0;
    }
    return &g_TexBankEntries[k];
}

TexBankEntry *TexBank_FindFree(int *out)
{
    int i;
    TexBankEntry *e;
    for (i = 0, e = g_TexBankEntries; i < 128; i++, e++) {
        if (e->id == -1 && e->textures == 0)
            break;
    }
    if (i == 128)
        return 0;
    if (out)
        *out = i;
    return e;
}

TexRef *TexBank_GetImage(int h)
{
    int id = h >> 16;
    int i;
    TexBankEntry *e;
    if (id == -1 || id < 0 || id >= 0x400)
        return 0;
    i = h & 0xFFFF;
    e = TexBank_Get(id);
    if (!e)
        return 0;
    if (i >= e->count && id != 0 && id != 1)
        return 0;
    if (id != 0 && id != 1 && ((int)((TexRef *)e->textures)[i].texture) == 0)
        return 0;
    return &((TexRef *)e->textures)[i];
}

void *TexBank_New(int p0, int p1)
{
    int l0;
    TexBankEntry *r0 = TexBank_FindFree((&l0));
    if (r0 == 0) {
        return 0;
    }
    int r1 = __vec_new(0, p1, 0x18, (&TexRef_Ctor));
    r0->textures = (void *)(r1);
    r0->id = p0;
    r0->count = p1;
    r0->file = (void *)(0);
    TexBank_SetSlot(p0, l0);
    return r0;
}

void TexBank_Free(int x)
{
    void *p = TexBank_Get(x);
    if (p)
        TexBank_Destroy((TexBankEntry *)p);
}

unsigned int TexBank_Load(char *param_1, int param_2, unsigned int param_3)
{
    int new_var;
    short new_var2;
    void *pvVar1;
    int *piVar2;
    int local_20;
    new_var2 = param_3 & 0xff;
    do {
    } while (0);
    new_var = (int)TexBank_Get(param_2);
    pvVar1 = (void *)new_var;
    if (pvVar1 != ((void *)(0x0 ^ 0))) {
        return 1;
    }
    piVar2 = (int *)TexBank_FindFree(&local_20);
    if (piVar2 == (int *)0x0) {
        return 0;
    }
    TexPack_Load(param_1, piVar2, new_var2);
    TexBank_SetSlot(param_2, local_20);
    *piVar2 = param_2;
    return 1;
}

void TexBank_DestroyStub(void)
{
}

typedef struct A {
    char pad[0x10];
    void *p;
    char pad1[0xC];
} A;

typedef struct B {
    char pad[0xC];
    void *p;
} B;

void TexBank_DeleteResource(Texture *o)
{
    int i;
    if (o == 0)
        return;
    if (((A *)o->image)) {
        for (i = 0; i < o->imageCount; i++) {
            if (((A *)o->image)[i].p) {
                Edram_Delete(((A *)o->image)[i].p);
                ((A *)o->image)[i].p = 0;
            }
        }
        Edram_Delete(((A *)o->image));
        o->image = 0;
    }
    if (((B *)o->palette)) {
        for (i = 0; i < o->paletteCount; i++) {
            if (((B *)o->palette)[i].p) {
                Edram_Delete(((B *)o->palette)[i].p);
                ((B *)o->palette)[i].p = 0;
            }
        }
        Edram_Delete(((B *)o->palette));
        o->palette = 0;
    }
    Edram_Delete(o);
}

struct GetResourceSizeA {
    int f0;
    int f4;
    int f8;
    int size;
    int p[4];
};

struct GetResourceSizeB {
    int f0;
    int size;
    int p[2];
};

int TexBank_GetResourceSize(Texture *p)
{
    if (!p)
        return 0;
    int n = Size_Align16OrFail(0x10);
    n += Size_Align16OrFail(p->imageCount * 0x20);
    for (int i = 0; i < p->imageCount; i++)
        n += Size_Align16OrFail(((struct GetResourceSizeA *)p->image)[i].size);
    if (p->paletteCount) {
        n += Size_Align16OrFail(p->paletteCount * 0x10);
        for (int i = 0; i < p->paletteCount; i++)
            n += Size_Align16OrFail(((struct GetResourceSizeB *)p->palette)[i].size);
    }
    return n;
}

void TexBank_SetUseEdram(unsigned char v)
{
    g_UseEdramTextures = v;
}

typedef struct SubB {
    int format;
    int size;
    int f08;
    void *colors;
} SubB;

Texture *TexBank_CreateResource(Texture *a0)
{
    int err = 0;
    Texture *dst;
    int i;
    if (!g_UseEdramTextures) {
        return 0;
    }
    if (Edram_GetFreeSize() < TexBank_GetResourceSize(a0)) {
        return 0;
    }
    dst = (Texture *)Edram_New(0x10, D_089BE460, 0x303);
    if (!dst) {
        return 0;
    }
    memset(dst, 0, 0x10);
    dst->image = (TexImage *)Edram_New(a0->imageCount * 0x20, D_089BE460, 0x309);
    if (!((TexImage *)dst->image)) {
        TexBank_DeleteResource(dst);
        return 0;
    }
    memset(((TexImage *)dst->image), 0, a0->imageCount * 0x20);
    dst->imageCount = a0->imageCount;
    dst->paletteCount = a0->paletteCount;
    if (((TexImage *)dst->image)) {
        for (i = 0; i < a0->imageCount; i++) {
            memcpy(&((TexImage *)dst->image)[i], &((TexImage *)a0->image)[i], 0x20);
            ((TexImage *)dst->image)[i].data = Edram_New(((TexImage *)a0->image)[i].size, D_089BE460, 0x31A);
            if (((TexImage *)dst->image)[i].data) {
                memcpy(
                    ((TexImage *)dst->image)[i].data, ((TexImage *)a0->image)[i].data, ((TexImage *)a0->image)[i].size);
            } else {
                err = 1;
                break;
            }
        }
        if (!err) {
            if (a0->paletteCount) {
                dst->palette = (Palette *)(SubB *)Edram_New(a0->paletteCount * 0x10, D_089BE460, 0x326);
                if (((SubB *)dst->palette)) {
                    memset(((SubB *)dst->palette), 0, a0->paletteCount * 0x10);
                    for (i = 0; i < a0->paletteCount; i++) {
                        memcpy(&((SubB *)dst->palette)[i], &((SubB *)a0->palette)[i], 0x10);
                        ((SubB *)dst->palette)[i].colors = Edram_New(((SubB *)dst->palette)[i].size, D_089BE460, 0x32D);
                        if (((SubB *)dst->palette)[i].colors) {
                            memcpy(((SubB *)dst->palette)[i].colors, ((SubB *)a0->palette)[i].colors,
                                ((SubB *)dst->palette)[i].size);
                        } else {
                            err = 1;
                            break;
                        }
                    }
                } else {
                    err = 1;
                }
            } else {
                dst->palette = 0;
            }
        }
    }
    if (err == 1) {
        TexBank_DeleteResource(dst);
        dst = 0;
    }
    return dst;
}
