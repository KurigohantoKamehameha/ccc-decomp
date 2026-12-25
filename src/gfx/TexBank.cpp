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

void TexBank_SetSlot(int id, int slot)
{
    if (id != -1 && id >= 0 && id < 0x400)
        g_TexBankSlots[id] = slot;
}

TexBankEntry *TexBank_Get(int id)
{
    int slot;
    if (id == -1 || id < 0 || id >= 0x400)
        return 0;
    slot = g_TexBankSlots[id];
    if (slot == -1) {
        int i;
        TexBankEntry *entry;
        for (i = 0, entry = g_TexBankEntries; i < 128; i++, entry++) {
            if (entry->id == id)
                return entry;
        }
        return 0;
    }
    return &g_TexBankEntries[slot];
}

TexBankEntry *TexBank_FindFree(int *out)
{
    int i;
    TexBankEntry *entry;
    for (i = 0, entry = g_TexBankEntries; i < 128; i++, entry++) {
        if (entry->id == -1 && entry->textures == 0)
            break;
    }
    if (i == 128)
        return 0;
    if (out)
        *out = i;
    return entry;
}

TexRef *TexBank_GetImage(int handle)
{
    int id = handle >> 16;
    int index;
    TexBankEntry *entry;
    if (id == -1 || id < 0 || id >= 0x400)
        return 0;
    index = handle & 0xFFFF;
    entry = TexBank_Get(id);
    if (!entry)
        return 0;
    if (index >= entry->count && id != 0 && id != 1)
        return 0;
    if (id != 0 && id != 1 && ((int)((TexRef *)entry->textures)[index].texture) == 0)
        return 0;
    return &((TexRef *)entry->textures)[index];
}

void *TexBank_New(int id, int count)
{
    int slot;
    TexBankEntry *entry = TexBank_FindFree(&slot);
    if (entry == 0) {
        return 0;
    }
    int textures = __vec_new(0, count, 0x18, &TexRef_Ctor);
    entry->textures = (void *)textures;
    entry->id = id;
    entry->count = count;
    entry->file = (void *)0;
    TexBank_SetSlot(id, slot);
    return entry;
}

void TexBank_Free(int id)
{
    void *entry = TexBank_Get(id);
    if (entry)
        TexBank_Destroy((TexBankEntry *)entry);
}

unsigned int TexBank_Load(char *name, int id, unsigned int flags)
{
    int new_var;
    short new_var2;
    void *existing;
    int *entry;
    int slot;
    new_var2 = flags & 0xff;
    do {
    } while (0);
    new_var = (int)TexBank_Get(id);
    existing = (void *)new_var;
    if (existing != ((void *)(0x0 ^ 0))) {
        return 1;
    }
    entry = (int *)TexBank_FindFree(&slot);
    if (entry == (int *)0x0) {
        return 0;
    }
    TexPack_Load(name, entry, new_var2);
    TexBank_SetSlot(id, slot);
    *entry = id;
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

void TexBank_DeleteResource(Texture *texture)
{
    int i;
    if (texture == 0)
        return;
    if (((A *)texture->image)) {
        for (i = 0; i < texture->imageCount; i++) {
            if (((A *)texture->image)[i].p) {
                Edram_Delete(((A *)texture->image)[i].p);
                ((A *)texture->image)[i].p = 0;
            }
        }
        Edram_Delete(((A *)texture->image));
        texture->image = 0;
    }
    if (((B *)texture->palette)) {
        for (i = 0; i < texture->paletteCount; i++) {
            if (((B *)texture->palette)[i].p) {
                Edram_Delete(((B *)texture->palette)[i].p);
                ((B *)texture->palette)[i].p = 0;
            }
        }
        Edram_Delete(((B *)texture->palette));
        texture->palette = 0;
    }
    Edram_Delete(texture);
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

int TexBank_GetResourceSize(Texture *texture)
{
    if (!texture)
        return 0;
    int totalSize = Size_Align16OrFail(0x10);
    totalSize += Size_Align16OrFail(texture->imageCount * 0x20);
    for (int i = 0; i < texture->imageCount; i++)
        totalSize += Size_Align16OrFail(((struct GetResourceSizeA *)texture->image)[i].size);
    if (texture->paletteCount) {
        totalSize += Size_Align16OrFail(texture->paletteCount * 0x10);
        for (int i = 0; i < texture->paletteCount; i++)
            totalSize += Size_Align16OrFail(((struct GetResourceSizeB *)texture->palette)[i].size);
    }
    return totalSize;
}

void TexBank_SetUseEdram(unsigned char useEdram)
{
    g_UseEdramTextures = useEdram;
}

typedef struct SubB {
    int format;
    int size;
    int f08;
    void *colors;
} SubB;

Texture *TexBank_CreateResource(Texture *src)
{
    int err = 0;
    Texture *dst;
    int i;
    if (!g_UseEdramTextures) {
        return 0;
    }
    if (Edram_GetFreeSize() < TexBank_GetResourceSize(src)) {
        return 0;
    }
    dst = (Texture *)Edram_New(0x10, D_089BE460, 0x303);
    if (!dst) {
        return 0;
    }
    memset(dst, 0, 0x10);
    dst->image = (TexImage *)Edram_New(src->imageCount * 0x20, D_089BE460, 0x309);
    if (!((TexImage *)dst->image)) {
        TexBank_DeleteResource(dst);
        return 0;
    }
    memset(((TexImage *)dst->image), 0, src->imageCount * 0x20);
    dst->imageCount = src->imageCount;
    dst->paletteCount = src->paletteCount;
    if (((TexImage *)dst->image)) {
        for (i = 0; i < src->imageCount; i++) {
            memcpy(&((TexImage *)dst->image)[i], &((TexImage *)src->image)[i], 0x20);
            ((TexImage *)dst->image)[i].data = Edram_New(((TexImage *)src->image)[i].size, D_089BE460, 0x31A);
            if (((TexImage *)dst->image)[i].data) {
                memcpy(((TexImage *)dst->image)[i].data, ((TexImage *)src->image)[i].data,
                    ((TexImage *)src->image)[i].size);
            } else {
                err = 1;
                break;
            }
        }
        if (!err) {
            if (src->paletteCount) {
                dst->palette = (Palette *)(SubB *)Edram_New(src->paletteCount * 0x10, D_089BE460, 0x326);
                if (((SubB *)dst->palette)) {
                    memset(((SubB *)dst->palette), 0, src->paletteCount * 0x10);
                    for (i = 0; i < src->paletteCount; i++) {
                        memcpy(&((SubB *)dst->palette)[i], &((SubB *)src->palette)[i], 0x10);
                        ((SubB *)dst->palette)[i].colors = Edram_New(((SubB *)dst->palette)[i].size, D_089BE460, 0x32D);
                        if (((SubB *)dst->palette)[i].colors) {
                            memcpy(((SubB *)dst->palette)[i].colors, ((SubB *)src->palette)[i].colors,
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
