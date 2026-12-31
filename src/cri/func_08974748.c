#include "game/ref.h"

struct Work { char pad00[0x170]; REF(void) cheap; char pad174[0x24]; REF(void) heap; };
extern const char D_08A224D4[];
extern void *criCheap_Allocate(void *, int, int);
extern void *func_08985340(void *, int);
extern int func_089848EC(int, const char *);

void *func_08974748(struct Work *work, int size, int unused, int align)
{
    void *memory;
    if (work->cheap != 0) {
        memory = criCheap_Allocate(work->cheap, size, align);
        if (memory != 0)
            return memory;
    }
    if (work->heap != 0)
        return func_08985340(work->heap, size + align);
    func_089848EC(0, D_08A224D4);
    return 0;
}
