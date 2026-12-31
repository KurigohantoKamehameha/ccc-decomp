#include "game/ref.h"

typedef void (*Ctor)(void *, void *);
typedef void (*DefaultCtor)(void *, int, int, int, int, int, int, int, int);
typedef void (*Dtor)(void *, int);
typedef void *(*New)(unsigned);
typedef void (*Release)(void *);
struct ArrayGuard {
    REF(char) array;
    int count;
    unsigned width;
    int done, constructing, release;
    REF_OF(Dtor) dtor;
    REF_OF(Release) release_fn;
    int sized;
};
struct GuardLink {
    REF(struct GuardLink) next;
    char kind;
    REF(struct ArrayGuard) guard;
    int saved[25];
};
extern REF(struct GuardLink) D_08A2B96C;
extern void EhStack_PushArrayAlloc(struct GuardLink *, struct ArrayGuard *, int);
extern void *Mem_NewArray(unsigned);

static inline char *reserve(unsigned total, New create, int prefix) {
    char *block;

    if (create == 0)
        block = (char *)Mem_NewArray(total);
    else
        block = (char *)create(total);
    if (block)
        block += prefix;
    return block;
}

char *__0FRarray_new_generalPviUiTBPFPv_vPFPvi_vPFUi_PvTFNDCTD(char *array, int count, unsigned width, char *source,
    Ctor ctor, Dtor dtor, New create, Release release, int sized, int placed, int unused, int prefix) {
    struct GuardLink link;
    struct ArrayGuard guard;
    int guarded, owned;

    owned = array == 0;
    guarded = dtor != 0;
    guarded |= owned;
    if (array == 0 || placed) {
        int size = count * width;
        // Never set in the original either, which always runs as if it were 0.
#ifdef CCC_PORT
        int failed = 0;
#else
        int failed;
#endif

        if (array == 0) {
            char *block = reserve(prefix + size, create, prefix);
            array = block;
            if (block == 0)
                goto done;
        }
        if (prefix) {
            int *header = (int *)(array - prefix);
            int check = ~count;
            header[0] = size;
            header[1] = check;
        }
        if (failed)
            goto done;
    }
    if (guarded) {
        EhStack_PushArrayAlloc(&link, &guard, 1);
        guard.release = owned;
        guard.count = count;
        guard.width = width;
        guard.dtor = dtor;
        guard.release_fn = release;
        guard.sized = sized;
        guard.array = array;
    }
    if (ctor) {
        int i;
        char *item;

        for (i = 0, item = array; i < count; i++) {
            if (source == 0)
                ((DefaultCtor)ctor)(item, 0, 0, 0, 0, 0, 0, 0, 0);
            else
                ctor(item, source);
            if (dtor)
                guard.done++;
            if (source)
                source += width;
            item += width;
        }
    }
    if (guarded)
        D_08A2B96C = D_08A2B96C->next;
done:
    return array;
}
