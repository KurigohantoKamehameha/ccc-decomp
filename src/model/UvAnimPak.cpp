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

struct Elem {
    char p0[0x1C];
    void *data;
    int id;
};

struct Res {
    void *file;
    Elem *anims;
    int count;
    int refCount;

    static void *operator new(unsigned n) { return Mem_New(n); }

    static void *operator new(unsigned n, int k) { return Heap3_NewTagged(n, k); }
};

inline void *New(unsigned size)
{
    unsigned n = size;
    return Heap_NewOrFail(Heap_Get(3), n, 0x25, 0x10, D_089BE4A0, 0x9D);
}

inline Elem *NewPool(int c)
{
    Elem *element = 0;
    int n;
    int p = (int)New((n = c) * sizeof(Elem) + g_ArrayHeaderSize);
    if (p) {
        int zd = g_ArrayHeaderSize;
        element = (Elem *)func_0898854C((char *)(p + zd), n, sizeof(Elem), UvAnimData_Ctor, 0);
    }
    return element;
}

void *UvAnimPak_Load(const char *name, unsigned char pooled)
{
    Res *pak;
    if (pooled) {
        pak = new (1) Res;
        pak->file = PackFile_Load(name, 0, 0, -1, 0, 0, pooled);
        pak->count = PackFile_GetCount((ObjFilePack *)pak->file);
        pak->anims = NewPool(pak->count);
    } else {
        pak = new Res;
        pak->file = PackFile_Load(name, 0, 0, -1, 0, 0, 0);
        pak->count = PackFile_GetCount((ObjFilePack *)pak->file);
        pak->anims = (Elem *)func_089884F8(
            pak->count, sizeof(Elem), UvAnimData_Ctor, 0, (void *(*)(unsigned int))CharaModelPak_ArrayNew, 0, 0);
    }
    for (int i = 0; i < pak->count; i++) {
        Elem *d = &pak->anims[i];
        d->data = PackFile_GetData((ObjFilePack *)pak->file, i);
        UvAnimData_Relocate((UvAnimData *)&pak->anims[i]);
        Elem *e = &pak->anims[i];
        e->id = atoi(PackFile_GetName((ObjFilePack *)pak->file, i));
    }
    pak->refCount = 1;
    return pak;
}

struct El {
    char p[0x1C];
    int data;
    char q[4];
};

void UvAnimPak_Release(UvAnimPak *uvAnimPak)
{
    if (!uvAnimPak)
        return;
    if (uvAnimPak->refCount == 1) {
        if (uvAnimPak->anims) {
            int i;
            for (i = 0; i < uvAnimPak->count; i++)
                ((struct El *)uvAnimPak->anims)[i].data = 0;
            func_08988788(uvAnimPak->anims, -1, 0x24, UvAnimData_Dtor, CharaModelPak_ArrayDelete, 0);
        }
        if (uvAnimPak->file) {
            File_Free(*(void **)uvAnimPak->file);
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

struct E {
    int w[8];
    int id2;
};

struct T {
    int a;
    E *anims;
    int count;
};

int UvAnimPak_Play(void *pak, Model *model, int id, float time)
{
    E *found = 0;
    if ((T *)pak) {
        int i;
        for (i = 0; i < ((T *)pak)->count; i++) {
            E *entry = &((T *)pak)->anims[i];
            if (entry->id2 == id) {
                found = entry;
                break;
            }
        }
    }
    model->uvTime = time;
    Model_SetUvAnim(model, (int *)found);
    return 1;
}
