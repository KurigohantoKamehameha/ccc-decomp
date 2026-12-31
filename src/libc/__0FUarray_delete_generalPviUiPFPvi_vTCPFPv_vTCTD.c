#include "game/ref.h"
#include "game/addr.h"

typedef void (*Dtor)(void *, int);
typedef void (*Release)(void *);

struct ArrayGuard {
    REF(char) array;
    int count;
    unsigned width;
    int done;
    int constructing;
    int release;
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
extern void func_089887B4(void);
extern void __0FKfree_arrayPvUiPFPvi_vPFPv_viTC(void *, unsigned, Dtor, Release, int, int);

void __0FUarray_delete_generalPviUiPFPvi_vTCPFPv_vTCTD(char *array, int count, unsigned width, Dtor dtor, int release,
                                                       Release release_fn, int sized, int prefix)
{
    unsigned size = 0;
    struct GuardLink link;
    struct ArrayGuard guard;
    int i;
    char *p;

    if (array) {
        EhStack_PushArrayAlloc(&link, &guard, 0);
        guard.release = release;
        guard.array = array;
        guard.count = count;
        guard.width = width;
        guard.dtor = dtor;
        guard.release_fn = release_fn;
        guard.sized = sized;
        if (count == -1) {
            unsigned total;
            total = 0;
            if (prefix != 0) {
                int *cell = (int *)(array - prefix);
                total = cell[0];
                if (total != width * ~cell[1])
                    func_089887B4();
            }
            size = total;
            count = size / width;
        }
        guard.count = count;
        if (dtor) {
            p = array + (count - 1) * width;
            for (i = 0; i < count; i++) {
                guard.done++;
                dtor(p, 2);
                p -= width;
            }
        }
        D_08A2B96C = D_08A2B96C->next;
        if (release)
            __0FKfree_arrayPvUiPFPvi_vPFPv_viTC(array, size, dtor, release_fn, sized, prefix);
    }
}
