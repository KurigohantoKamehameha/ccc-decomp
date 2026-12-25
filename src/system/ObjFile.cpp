#include "game/obj_file.h"
#include "game/heap_funcs.h"
#include "game/libc_funcs.h"
#include "game/list_link_funcs.h"
#include "game/obj_file_entry_funcs.h"
#include "game/obj_file_funcs.h"
#include "game/obj_file_globals.h"
#include "game/pack_file_funcs.h"

extern "C" {
extern char D_08A29A0C[];
extern void __record_needed_destruction(void *);
}

void ObjFile_FreeBuffers(ObjFileEntry *objFileEntry)
{
    if (!objFileEntry)
        return;
    if (objFileEntry->source.data) {
        if (objFileEntry->freeFn)
            objFileEntry->freeFn(objFileEntry->source.data);
        else
            Heap_FreeOrFail(Heap_Get(objFileEntry->heap), objFileEntry->source.data);
    }
    if (objFileEntry->packRefs) {
        if (objFileEntry->freeFn)
            objFileEntry->freeFn(objFileEntry->packRefs);
        else
            Heap_FreeOrFail(Heap_Get(objFileEntry->heap), objFileEntry->packRefs);
    }
}

void *ObjFile_FindDataByName(const char *name, int ref, int *size)
{
    ObjFileEntry *n;
    for (n = g_ObjFileList.first; n; n = n->next) {
        if (n->flags & 1) {
            int i;
            for (i = 0; i < n->pack.count; i++) {
                const char *s = PackFile_GetName(&n->pack, i);
                if (s && strcmp(name, s) == 0) {
                    if (ref)
                        n->packRefs[i]++;
                    if (size)
                        *size = PackFile_GetSize(&n->pack, i);
                    return PackFile_GetData(&n->pack, i);
                }
            }
        } else if (strcmp(name, n->name) == 0) {
            if (ref)
                n->refs++;
            if (size)
                *size = n->info.size;
            return n->source.data;
        }
    }
    return 0;
}

ObjFileEntry *ObjFile_CreateEntry(const char *name, int mode, unsigned int flags, int heap, int owner)
{
    ObjFileEntry *e = 0;
    void *m;
    if (flags & 4)
        m = Heap_NewTaggedOrFail(Heap_Get(3), sizeof(ObjFileEntry), 2, 0x10, D_089BE6B8, 0x223);
    else
        m = Heap_NewOrFail(Heap_Get(3), sizeof(ObjFileEntry), 2, 0x10, D_089BE6B8, 0x223);
    {
        void *n = m;
        if (n) {
            ObjFileEntry_Ctor((ObjFileEntry *)n);
            e = (ObjFileEntry *)n;
        }
    }
    e->source.mode = mode;
    e->flags = flags;
    e->refs = 1;
    e->info.heap = heap;
    e->heap = owner;
    strcpy(e->name, name);
    ListLink_InsertAfter((ListLink *)&g_ObjFileList, (ListLink *)e);
    return e;
}

ObjFileEntry *ObjFile_CreateBufferEntry(const char *name, int mode, unsigned int flags, int heap, int owner)
{
    ObjFileEntry *e = 0;
    void *m;
    if (flags & 4)
        m = Heap_NewTaggedOrFail(Heap_Get(3), sizeof(ObjFileEntry), 2, 0x10, D_089BE6B8, 0x23C);
    else
        m = Heap_NewOrFail(Heap_Get(3), sizeof(ObjFileEntry), 2, 0x10, D_089BE6B8, 0x23C);
    {
        void *n = m;
        if (n) {
            ObjFileEntry_Ctor((ObjFileEntry *)n);
            e = (ObjFileEntry *)n;
        }
    }
    e->source.mode = mode;
    e->flags = flags | 0x10;
    e->refs = 1;
    e->info.heap = heap;
    e->heap = owner;
    strcpy(e->name, name);
    ListLink_InsertAfter((ListLink *)&g_ObjFileList, (ListLink *)e);
    return e;
}

ObjFileEntry *ObjFile_CreatePackEntry(const char *name, void *data, unsigned int flags, int size, int heap,
    void *(*create)(int, int), void (*release)(void *))
{
    ObjFileEntry *r = 0;
    ObjFileEntry *n;
    int bytes;
    if (flags & 4)
        n = (ObjFileEntry *)Heap_NewTaggedOrFail(Heap_Get(3), sizeof(ObjFileEntry), 2, 16, D_089BE6B8, 0x25D);
    else
        n = (ObjFileEntry *)Heap_NewOrFail(Heap_Get(3), sizeof(ObjFileEntry), 2, 16, D_089BE6B8, 0x25D);
    {
        ObjFileEntry *t = n;
        if (t) {
            ObjFileEntry_Ctor(t);
            r = t;
        }
    }
    n = r;
    if (!n)
        return 0;
    n->source.data = data;
    n->flags = flags | 1;
    n->refs = 1;
    n->info.size = size;
    n->heap = heap;
    n->freeFn = release;
    n->pack.data = n->source.data;
    n->pack.count = PackFile_GetCount(&n->pack);
    bytes = n->pack.count * 4;
    if ((flags & 0x20000) && create && release)
        n->packRefs = (int *)create(bytes, 16);
    else if (flags & 4)
        n->packRefs = (int *)Heap_NewTaggedOrFail(Heap_Get(heap), bytes, 3, 16, D_089BE6B8, 0x27C);
    else
        n->packRefs = (int *)Heap_NewOrFail(Heap_Get(heap), bytes, 3, 16, D_089BE6B8, 0x284);
    memset(n->packRefs, 0, bytes);
    strcpy(n->name, name);
    ListLink_InsertAfter((ListLink *)&g_ObjFileList, (ListLink *)n);
    return r;
}

ObjFileEntry *ObjFile_ResetPackRefs(ObjFileEntry *objFileEntry, int u, void *data, unsigned int flags, int size,
    int heap, void *(*create)(int, int), void (*release)(void *))
{
    int bytes;
    if (!objFileEntry)
        return 0;
    if (objFileEntry->packRefs) {
        if (objFileEntry->freeFn)
            objFileEntry->freeFn(objFileEntry->packRefs);
        else
            Heap_FreeOrFail(Heap_Get(objFileEntry->heap), objFileEntry->packRefs);
    }
    objFileEntry->source.data = data;
    objFileEntry->flags = flags | 1;
    objFileEntry->refs = 1;
    objFileEntry->info.size = size;
    objFileEntry->heap = heap;
    objFileEntry->freeFn = release;
    objFileEntry->pack.data = data;
    objFileEntry->pack.count = PackFile_GetCount(&objFileEntry->pack);
    bytes = objFileEntry->pack.count * 4;
    if ((flags & 0x20000) && create && release)
        objFileEntry->packRefs = (int *)create(bytes, 16);
    else if (flags & 4)
        objFileEntry->packRefs = (int *)Heap_NewTaggedOrFail(Heap_Get(heap), bytes, 3, 16, D_089BE6B8, 0x2B6);
    else
        objFileEntry->packRefs = (int *)Heap_NewOrFail(Heap_Get(heap), bytes, 3, 16, D_089BE6B8, 0x2BE);
    memset(objFileEntry->packRefs, 0, bytes);
    return objFileEntry;
}

struct N {
    int a;
    N *next;
    int p[4];
    char name[1];
};

extern void *ObjFile_FindEntry(const char *s)
{
    N *n;
    for (n = ((N *)g_ObjFileList.first); n; n = n->next) {
        if (strcmp(n->name, s) == 0)
            return n;
    }
    return 0;
}

struct F {
    int a;
    struct F *next;
    int flags;
};

int ObjFile_ReleaseByFlags(int mask, int skip)
{
    int n = 0;
    struct F *f, *next;
    for (f = ((F *)g_ObjFileList.first); f; f = next) {
        next = f->next;
        if ((f->flags & mask) && !(f->flags & skip)) {
            ObjFile_FreeBuffers((ObjFileEntry *)f);
            ListLink_Remove((ListLink *)f);
            ListLink_Dtor((ObjFileEntry *)f, 0);
            Heap_FreeOrFail(Heap_Get(3), f);
            n++;
        }
    }
    return n;
}

static inline void FreeBuffers(ObjFileEntry *e)
{
    if (e->source.data) {
        if (e->freeFn)
            e->freeFn(e->source.data);
        else
            Heap_FreeOrFail(Heap_Get(e->heap), e->source.data);
    }
    if (e->packRefs) {
        if (e->freeFn)
            e->freeFn(e->packRefs);
        else
            Heap_FreeOrFail(Heap_Get(e->heap), e->packRefs);
    }
}

int ObjFile_ReleaseFlag10(void)
{
    int n = 0;
    ObjFileEntry *next = 0;
    ObjFileEntry *e = g_ObjFileList.first;
    while (e) {
        next = e->next;
        if (e->flags & 0x10) {
            FreeBuffers(e);
            ListLink_Remove((ListLink *)e);
            ListLink_Dtor(e, 0);
            Heap_FreeOrFail(Heap_Get(3), e);
            n++;
        }
        e = next;
    }
    return n;
}

void ObjFile_InitGlobal(void)
{
    ObjFileEntry_Ctor((ObjFileEntry *)&g_ObjFileList);
    __record_needed_destruction(D_08A29A0C);
}
