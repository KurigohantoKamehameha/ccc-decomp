#include "game/ref.h"

struct Entry { REF_FUNCTION(int, check, (int)); int arg; int data; };
struct Elem { char pad00[8]; REF(struct Entry) entry; };
struct Owner { char pad00[0x5C]; REF(void) list; };
extern struct Elem *func_089773E0(void *);
extern void func_08977460(void *, void *, int);

int func_0897718C(struct Owner *owner)
{
    struct Elem *elem = func_089773E0(owner->list);
    struct Entry *entry;
    if (elem == 0)
        return 0;
    entry = elem->entry;
    switch (entry->check(entry->arg)) {
    case 0:
        func_08977460(owner->list, &entry->data, 0);
        break;
    case 1:
        func_08977460(owner->list, &entry->data, 1);
        break;
    case 2:
        break;
    }
    return 1;
}
