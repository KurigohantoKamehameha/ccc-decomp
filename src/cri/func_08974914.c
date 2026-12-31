#include "game/ref.h"

struct Hooks { REF(void) fetch; REF(void) release; REF(void) arg; };
struct Settings { int f[8]; };
struct List { int count, last; };
struct Reader { int state, f04; struct List lists[3]; char pad20[0x12C]; int f14C, f150, f154; long long f158, f160; int f168, f16C; REF(void) heap; int heapSize; REF_FUNCTION(void, open, (void)); REF_FUNCTION(void, close, (void)); REF(void) self; char f184[0x14]; char f198[4]; int f19C, f1A0, f1A4, f1A8, f1AC, f1B0, f1B4; long long f1B8; };
extern int D_08AF111C;
extern struct Hooks D_08AF1120;
extern void func_08974748(void);
extern void func_089747E0(void);
extern void *criCheap_Create(void *, int, int);
extern void func_08976230(void *, void *, void *, void *, void *);
extern int func_0896E918(int, struct Settings *);

struct Reader *func_08974914(struct Reader *reader, void *work, int size)
{
    struct Settings settings;
    struct List *list;
    reader->state = 0;
    list = reader->lists;
    reader->lists[0].count = 0;
    list[1].count = 0;
    reader->lists[0].last = 0;
    list[1].last = 0;
    list = &reader->lists[1];
    list[1].count = 0;
    list[1].last = 0;
    reader->f158 = 0;
    reader->f160 = 0;
    reader->open = func_08974748;
    reader->close = func_089747E0;
    reader->f04 = 0;
    reader->f168 = 0;
    reader->f14C = 0;
    reader->f19C = 0;
    reader->self = reader;
    if (work != 0) {
        reader->heap = criCheap_Create(work, size, 2);
        reader->heapSize = reader->heap != 0 ? size : 0;
        if (D_08AF111C != 0)
            func_08976230(reader->f198, reader->f184, D_08AF1120.fetch, D_08AF1120.arg, D_08AF1120.release);
        else
            func_08976230(reader->f198, reader->f184, 0, 0, 0);
    } else {
        reader->heap = 0;
        reader->heapSize = 0;
        func_08976230(reader->f198, reader->f184, D_08AF1120.fetch, D_08AF1120.arg, D_08AF1120.release);
    }
    func_0896E918(0, &settings);
    reader->f1A4 = 1;
    reader->f1B8 = 0;
    reader->f1A0 = settings.f[6];
    reader->f1A8 = 0;
    reader->f1AC = 0;
    reader->f1B0 = 0;
    return reader;
}
