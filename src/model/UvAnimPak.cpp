#include "game/ref.h"
#include "game/addr.h"
#include "game/new_size.h"
#include "game/uv_anim_pak.h"
#include "game/chara_model_pak_funcs.h"
#include "game/chara_model_pak_globals.h"
#include "game/file_funcs.h"
#include "game/heap3_funcs.h"
#include "game/heap_funcs.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/mem_globals.h"
#include "game/model.h"
#include "game/model_funcs.h"
#include "game/pack_file_funcs.h"
#include "game/uv_anim_data_funcs.h"
#include "game/uv_anim_pak_funcs.h"

extern "C" {
void *func_0898854C(char *, int, int, void *(*)(void *), int);
void *func_089884F8(int, int, void *(*)(void *), int, void *(*)(unsigned), int, int);
void func_08988788(void *, int, int, void *, void *, int);
}

struct UvAnimPakNew : UvAnimPak {
    static void *operator new(NewSize n) { return Mem_New(n); }

    static void *operator new(NewSize n, int k) { return Heap3_NewTagged(n, k); }
};

inline void *New(unsigned size)
{
    unsigned n = size;
    return Heap_NewOrFail(
        Heap_Get(HEAP_GAME), n, 0x25, 0x10, "p:/Game2/Fate/Fate//IePSPlib/System/IePSPMemory.h", 0x9D);
}

inline UvAnimPakEntry *NewPool(int c)
{
    UvAnimPakEntry *element = 0;
    int n;
    Addr p = (Addr)New((n = c) * sizeof(UvAnimPakEntry) + g_ArrayHeaderSize);
    if (p) {
        int zd = g_ArrayHeaderSize;
        element = (UvAnimPakEntry *)func_0898854C((char *)(p + zd), n, sizeof(UvAnimPakEntry), UvAnimData_Ctor, 0);
    }
    return element;
}

void *UvAnimPak_Load(const char *name, unsigned char pooled)
{
    UvAnimPakNew *pak;
    if (pooled) {
        pak = new (1) UvAnimPakNew;
        pak->file = PackFile_Load(name, 0, 0, -1, 0, 0, pooled);
        pak->count = PackFile_GetCount((ObjFilePack *)pak->file);
        pak->anims = NewPool(pak->count);
    } else {
        pak = new UvAnimPakNew;
        pak->file = PackFile_Load(name, 0, 0, -1, 0, 0, 0);
        pak->count = PackFile_GetCount((ObjFilePack *)pak->file);
        pak->anims = (UvAnimPakEntry *)func_089884F8(pak->count, sizeof(UvAnimPakEntry), UvAnimData_Ctor, 0,
            (void *(*)(unsigned int))CharaModelPak_ArrayNew, 0, 0);
    }
    for (int i = 0; i < pak->count; i++) {
        UvAnimPakEntry *d = &((UvAnimPakEntry *)pak->anims)[i];
        d->data = PackFile_GetData((ObjFilePack *)pak->file, i);
        UvAnimData_Relocate((UvAnimData *)&((UvAnimPakEntry *)pak->anims)[i]);
        UvAnimPakEntry *e = &((UvAnimPakEntry *)pak->anims)[i];
        e->id = atoi(PackFile_GetName((ObjFilePack *)pak->file, i));
    }
    pak->refCount = 1;
    return pak;
}

void UvAnimPak_Release(UvAnimPak *uvAnimPak)
{
    if (!uvAnimPak)
        return;
    if (uvAnimPak->refCount == 1) {
        if (uvAnimPak->anims) {
            int i;
            for (i = 0; i < uvAnimPak->count; i++)
                ((UvAnimPakEntry *)uvAnimPak->anims)[i].data = 0;
            func_08988788(uvAnimPak->anims, -1, sizeof(UvAnimPakEntry), UvAnimData_Dtor, CharaModelPak_ArrayDelete, 0);
        }
        if (uvAnimPak->file) {
            File_Free(*(REF(void) *)uvAnimPak->file);
            Mem_Free(uvAnimPak->file);
        }
        Mem_Free(uvAnimPak);
    } else if (uvAnimPak->refCount > 1)
        uvAnimPak->refCount--;
}

UvAnimPak *UvAnimPak_AddRef(UvAnimPak *uvAnimPak)
{
    if (uvAnimPak)
        uvAnimPak->refCount++;
    return uvAnimPak;
}

int UvAnimPak_Play(void *pak, Model *model, int id, float time)
{
    UvAnimPakEntry *found = 0;
    if ((UvAnimPak *)pak) {
        int i;
        for (i = 0; i < ((UvAnimPak *)pak)->count; i++) {
            UvAnimPakEntry *entry = &((UvAnimPak *)pak)->anims[i];
            if (entry->id == id) {
                found = entry;
                break;
            }
        }
    }
    model->uvTime = time;
    Model_SetUvAnim(model, (int *)found);
    return 1;
}
