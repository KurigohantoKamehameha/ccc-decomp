#include "game/ref.h"

struct Info { int f00; int binder; int start; int end; int flags; int f14; };
struct Cursor { int binder; int size; int next; };
struct Group { char pad[0x234]; int count; int f238; REF(struct Info) infos; int f240; int index; int f248[4]; int single; };

void func_08977894(struct Group *group, struct Cursor *cursor)
{
    int first = group->index;
    int index;
    struct Info *infos = group->infos;
    int start;
    if (first >= group->count) {
        cursor->next = -1;
        cursor->size = 0;
        cursor->binder = 0;
        return;
    }
    cursor->binder = infos[first].binder;
    start = infos[first].end;
    index = first;
    if (group->single == 0) {
        for (; infos[index].flags < 0; index++)
            ;
    }
    cursor->size = infos[index].end - start + infos[index].start;
    cursor->next = index + 1;
}
