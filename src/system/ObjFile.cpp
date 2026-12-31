#include "game/addr.h"
#include "game/obj_file.h"
#include "game/heap_funcs.h"
#include "game/libc_funcs.h"
#include "game/list_link_funcs.h"
#include "game/obj_file_entry_funcs.h"
#include "game/obj_file_funcs.h"
#include "game/obj_file_globals.h"
#include "game/pack_file_funcs.h"
#include "game/file_funcs.h"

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
    ObjFileEntry *entry;
    for (entry = g_ObjFileList.first; entry; entry = entry->next) {
        if (entry->flags & FILE_IS_PACK) {
            int i;
            for (i = 0; i < entry->pack.count; i++) {
                const char *s = PackFile_GetName(&entry->pack, i);
                if (s && strcmp(name, s) == 0) {
                    if (ref)
                        entry->packRefs[i]++;
                    if (size)
                        *size = PackFile_GetSize(&entry->pack, i);
                    return PackFile_GetData(&entry->pack, i);
                }
            }
        } else if (strcmp(name, entry->name) == 0) {
            if (ref)
                entry->refs++;
            if (size)
                *size = entry->info.size;
            return entry->source.data;
        }
    }
    return 0;
}

ObjFileEntry *ObjFile_CreateEntry(const char *name, Addr data, unsigned int flags, int size, int heap)
{
    ObjFileEntry *entry = 0;
    void *mem;
    if (flags & FILE_AT_HEAP_END)
        mem = Heap_NewTaggedOrFail(Heap_Get(HEAP_GAME), sizeof(ObjFileEntry), 2, 0x10,
            "p:/Game2/Fate/Fate/IePSPlib/System/ielib_objf.cpp", 0x223);
    else
        mem = Heap_NewOrFail(Heap_Get(HEAP_GAME), sizeof(ObjFileEntry), 2, 0x10,
            "p:/Game2/Fate/Fate/IePSPlib/System/ielib_objf.cpp", 0x223);
    {
        void *node = mem;
        if (node) {
            ObjFileEntry_Ctor((ObjFileEntry *)node);
            entry = (ObjFileEntry *)node;
        }
    }
    entry->source.address = data;
    entry->flags = flags;
    entry->refs = 1;
    entry->info.size = size;
    entry->heap = heap;
    strcpy(entry->name, name);
    ListLink_InsertAfter((ListLink *)&g_ObjFileList, (ListLink *)entry);
    return entry;
}

ObjFileEntry *ObjFile_CreateBufferEntry(const char *name, Addr data, unsigned int flags, int size, int heap)
{
    ObjFileEntry *entry = 0;
    void *mem;
    if (flags & FILE_AT_HEAP_END)
        mem = Heap_NewTaggedOrFail(Heap_Get(HEAP_GAME), sizeof(ObjFileEntry), 2, 0x10,
            "p:/Game2/Fate/Fate/IePSPlib/System/ielib_objf.cpp", 0x23C);
    else
        mem = Heap_NewOrFail(Heap_Get(HEAP_GAME), sizeof(ObjFileEntry), 2, 0x10,
            "p:/Game2/Fate/Fate/IePSPlib/System/ielib_objf.cpp", 0x23C);
    {
        void *node = mem;
        if (node) {
            ObjFileEntry_Ctor((ObjFileEntry *)node);
            entry = (ObjFileEntry *)node;
        }
    }
    entry->source.address = data;
    entry->flags = flags | FILE_COMPRESSED;
    entry->refs = 1;
    entry->info.size = size;
    entry->heap = heap;
    strcpy(entry->name, name);
    ListLink_InsertAfter((ListLink *)&g_ObjFileList, (ListLink *)entry);
    return entry;
}

ObjFileEntry *ObjFile_CreatePackEntry(const char *name, void *data, unsigned int flags, int size, int heap,
    void *(*create)(int, int), void (*release)(void *))
{
    ObjFileEntry *entry = 0;
    ObjFileEntry *n;
    int bytes;
    if (flags & FILE_AT_HEAP_END)
        n = (ObjFileEntry *)Heap_NewTaggedOrFail(Heap_Get(HEAP_GAME), sizeof(ObjFileEntry), 2, 16,
            "p:/Game2/Fate/Fate/IePSPlib/System/ielib_objf.cpp", 0x25D);
    else
        n = (ObjFileEntry *)Heap_NewOrFail(Heap_Get(HEAP_GAME), sizeof(ObjFileEntry), 2, 16,
            "p:/Game2/Fate/Fate/IePSPlib/System/ielib_objf.cpp", 0x25D);
    {
        ObjFileEntry *entryPtr = n;
        if (entryPtr) {
            ObjFileEntry_Ctor(entryPtr);
            entry = entryPtr;
        }
    }
    n = entry;
    if (!n)
        return 0;
    n->source.data = data;
    n->flags = flags | FILE_IS_PACK;
    n->refs = 1;
    n->info.size = size;
    n->heap = heap;
    n->freeFn = release;
    n->pack.data = n->source.data;
    n->pack.count = PackFile_GetCount(&n->pack);
    bytes = n->pack.count * 4;
    if ((flags & FILE_CUSTOM_MEMORY) && create && release)
        n->packRefs = (int *)create(bytes, 16);
    else if (flags & FILE_AT_HEAP_END)
        n->packRefs = (int *)Heap_NewTaggedOrFail(
            Heap_Get(heap), bytes, 3, 16, "p:/Game2/Fate/Fate/IePSPlib/System/ielib_objf.cpp", 0x27C);
    else
        n->packRefs = (int *)Heap_NewOrFail(
            Heap_Get(heap), bytes, 3, 16, "p:/Game2/Fate/Fate/IePSPlib/System/ielib_objf.cpp", 0x284);
    memset(n->packRefs, 0, bytes);
    strcpy(n->name, name);
    ListLink_InsertAfter((ListLink *)&g_ObjFileList, (ListLink *)n);
    return entry;
}

ObjFileEntry *ObjFile_ResetPackRefs(ObjFileEntry *objFileEntry, Addr u, void *data, unsigned int flags, int size,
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
    objFileEntry->flags = flags | FILE_IS_PACK;
    objFileEntry->refs = 1;
    objFileEntry->info.size = size;
    objFileEntry->heap = heap;
    objFileEntry->freeFn = release;
    objFileEntry->pack.data = data;
    objFileEntry->pack.count = PackFile_GetCount(&objFileEntry->pack);
    bytes = objFileEntry->pack.count * 4;
    if ((flags & FILE_CUSTOM_MEMORY) && create && release)
        objFileEntry->packRefs = (int *)create(bytes, 16);
    else if (flags & FILE_AT_HEAP_END)
        objFileEntry->packRefs = (int *)Heap_NewTaggedOrFail(
            Heap_Get(heap), bytes, 3, 16, "p:/Game2/Fate/Fate/IePSPlib/System/ielib_objf.cpp", 0x2B6);
    else
        objFileEntry->packRefs = (int *)Heap_NewOrFail(
            Heap_Get(heap), bytes, 3, 16, "p:/Game2/Fate/Fate/IePSPlib/System/ielib_objf.cpp", 0x2BE);
    memset(objFileEntry->packRefs, 0, bytes);
    return objFileEntry;
}

void *ObjFile_FindEntry(const char *name)
{
    ObjFileEntry *entry;
    for (entry = g_ObjFileList.first; entry; entry = entry->next) {
        if (strcmp(entry->name, name) == 0)
            return entry;
    }
    return 0;
}

int ObjFile_ReleaseByFlags(int mask, int skip)
{
    int count = 0;
    ObjFileEntry *entry, *next;
    for (entry = g_ObjFileList.first; entry; entry = next) {
        next = entry->next;
        if ((entry->flags & mask) && !(entry->flags & skip)) {
            ObjFile_FreeBuffers(entry);
            ListLink_Remove((ListLink *)entry);
            ListLink_Dtor((ListLink *)entry, 0);
            Heap_FreeOrFail(Heap_Get(HEAP_GAME), entry);
            count++;
        }
    }
    return count;
}

static inline void FreeBuffers(ObjFileEntry *entry)
{
    if (entry->source.data) {
        if (entry->freeFn)
            entry->freeFn(entry->source.data);
        else
            Heap_FreeOrFail(Heap_Get(entry->heap), entry->source.data);
    }
    if (entry->packRefs) {
        if (entry->freeFn)
            entry->freeFn(entry->packRefs);
        else
            Heap_FreeOrFail(Heap_Get(entry->heap), entry->packRefs);
    }
}

int ObjFile_ReleaseFlag10(void)
{
    int count = 0;
    ObjFileEntry *next = 0;
    ObjFileEntry *entry = g_ObjFileList.first;
    while (entry) {
        next = entry->next;
        if (entry->flags & FILE_COMPRESSED) {
            FreeBuffers(entry);
            ListLink_Remove((ListLink *)entry);
            ListLink_Dtor((ListLink *)entry, 0);
            Heap_FreeOrFail(Heap_Get(HEAP_GAME), entry);
            count++;
        }
        entry = next;
    }
    return count;
}

void ObjFile_InitGlobal(void)
{
    ObjFileEntry_Ctor((ObjFileEntry *)&g_ObjFileList);
    __record_needed_destruction(D_08A29A0C);
}

int ObjFile_FindValueByKey(Addr key)
{
    ObjFileEntry *entry;
    for (entry = g_ObjFileList.first; entry != 0; entry = entry->next) {
        if (entry->flags & FILE_IS_PACK) {
            int i;
            for (i = 0; i < entry->pack.count; i++) {
                if (key == (Addr)PackFile_GetData(&entry->pack, i))
                    return entry->packRefs[i];
            }
        } else if (key == (Addr)entry->source.data) {
            return entry->refs;
        }
    }
    return -1;
}

ObjFileEntry *ObjFileEntry_Ctor(ObjFileEntry *objFileEntry)
{
    ListLink_Ctor((ListLink *)objFileEntry);
    objFileEntry->pack.data = 0;
    objFileEntry->flags = 0;
    objFileEntry->refs = 0;
    objFileEntry->source.data = 0;
    objFileEntry->packRefs = 0;
    objFileEntry->newFn = 0;
    objFileEntry->freeFn = 0;
    return objFileEntry;
}
