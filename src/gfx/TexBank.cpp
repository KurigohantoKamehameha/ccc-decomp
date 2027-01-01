#include "game/ref.h"
#include "game/addr.h"
#include "game/tex_bank.h"
#include "game/edram_funcs.h"
#include "game/file_funcs.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/palette.h"
#include "game/size_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/tex_bank_globals.h"
#include "game/tex_ref.h"
#include "game/tex_ref_funcs.h"
#include "game/texture.h"

extern "C" {
extern int __vec_new(int, int, int, void *);
int TexPack_Load(const char *, int *, int);
extern int __vec_delete(void *, int, int, void *, int, int);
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
#ifdef CCC_PORT
    if (!entry->textures)
        return 0;
#endif
    if (index >= entry->count && id != 0 && id != 1)
        return 0;
    if (id != 0 && id != 1 && ((Addr)((TexRef *)entry->textures)[index].texture) == 0)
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
    Addr textures = __vec_new(0, count, 0x18, (void *)TexRef_Ctor);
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
    Addr new_var;
    short new_var2;
    void *existing;
    int *entry;
    int slot;
    new_var2 = flags & 0xff;
    do {
    } while (0);
    new_var = (Addr)TexBank_Get(id);
    existing = (void *)new_var;
    if (existing != ((void *)(0x0 ^ 0))) {
        return 1;
    }
    entry = (int *)TexBank_FindFree(&slot);
    if (entry == (int *)0x0) {
        return 0;
    }
    // Original bug: the slot is taken even when the file could not be loaded.
    TexPack_Load(name, entry, new_var2);
    TexBank_SetSlot(id, slot);
    *entry = id;
    return 1;
}

void TexBank_DestroyStub(void)
{
}

void TexBank_DeleteResource(Texture *texture)
{
    int i;
    if (texture == 0)
        return;
    if (texture->image) {
        for (i = 0; i < texture->imageCount; i++) {
            if (texture->image[i].data) {
                Edram_Delete(texture->image[i].data);
                texture->image[i].data = 0;
            }
        }
        Edram_Delete(texture->image);
        texture->image = 0;
    }
    if (texture->palette) {
        for (i = 0; i < texture->paletteCount; i++) {
            if (texture->palette[i].colors) {
                Edram_Delete(texture->palette[i].colors);
                texture->palette[i].colors = 0;
            }
        }
        Edram_Delete(texture->palette);
        texture->palette = 0;
    }
    Edram_Delete(texture);
}

Addr TexBank_GetResourceSize(Texture *texture)
{
    if (!texture)
        return 0;
    Addr totalSize = Size_Align16OrFail(0x10);
    totalSize += Size_Align16OrFail(texture->imageCount * 0x20);
    for (int i = 0; i < texture->imageCount; i++)
        totalSize += Size_Align16OrFail(texture->image[i].size);
    if (texture->paletteCount) {
        totalSize += Size_Align16OrFail(texture->paletteCount * 0x10);
        for (int i = 0; i < texture->paletteCount; i++)
            totalSize += Size_Align16OrFail(texture->palette[i].size);
    }
    return totalSize;
}

void TexBank_SetUseEdram(unsigned char useEdram)
{
    g_UseEdramTextures = useEdram;
}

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
    dst = (Texture *)Edram_New(0x10, "p:/Game2/Fate/Fate/IePSPlib/Graphic/2D/ie2d_texbnk_psp.cpp", 0x303);
    if (!dst) {
        return 0;
    }
    memset(dst, 0, 0x10);
    dst->image = (TexImage *)Edram_New(
        src->imageCount * 0x20, "p:/Game2/Fate/Fate/IePSPlib/Graphic/2D/ie2d_texbnk_psp.cpp", 0x309);
    if (!dst->image) {
        TexBank_DeleteResource(dst);
        return 0;
    }
    memset(dst->image, 0, src->imageCount * 0x20);
    dst->imageCount = src->imageCount;
    dst->paletteCount = src->paletteCount;
    if (dst->image) {
        for (i = 0; i < src->imageCount; i++) {
            memcpy(&dst->image[i], &src->image[i], 0x20);
            dst->image[i].data =
                Edram_New(src->image[i].size, "p:/Game2/Fate/Fate/IePSPlib/Graphic/2D/ie2d_texbnk_psp.cpp", 0x31A);
            if (dst->image[i].data) {
                memcpy(dst->image[i].data, src->image[i].data, src->image[i].size);
            } else {
                err = 1;
                break;
            }
        }
        if (!err) {
            if (src->paletteCount) {
                dst->palette = (Palette *)Edram_New(
                    src->paletteCount * 0x10, "p:/Game2/Fate/Fate/IePSPlib/Graphic/2D/ie2d_texbnk_psp.cpp", 0x326);
                if (dst->palette) {
                    memset(dst->palette, 0, src->paletteCount * 0x10);
                    for (i = 0; i < src->paletteCount; i++) {
                        memcpy(&dst->palette[i], &src->palette[i], 0x10);
                        dst->palette[i].colors = Edram_New(
                            dst->palette[i].size, "p:/Game2/Fate/Fate/IePSPlib/Graphic/2D/ie2d_texbnk_psp.cpp", 0x32D);
                        if (dst->palette[i].colors) {
                            memcpy(dst->palette[i].colors, src->palette[i].colors, dst->palette[i].size);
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

void TexBank_Destroy(TexBankEntry *entry)
{
    TexBank_DestroyStub();
    __vec_delete(entry->textures, -1, sizeof(TexRef), 0, 1, 0);
    REF(void) *file = (REF(void) *)entry->file;
    if (file) {
        File_Free(*file);
        Mem_Free(entry->file);
        entry->file = 0;
    }
    int id = entry->id;
    if (id != -1)
        TexBank_SetSlot(id, -1);
    entry->textures = 0;
    entry->id = -1;
}
