#include "game/funcs.h"
#include "game/protos.h"
typedef struct Obj { char pad[0x44]; int kind; } Obj;
typedef struct Node { Obj *obj; struct Node *next; } Node;
extern Node g_FileTaskList;
int strcmp(const char *a, const char *b);
Obj *FileTask_FindByBaseName(const char *name)
{
    Node *n;
    for (n = g_FileTaskList.next; n != &g_FileTaskList; n = n->next) {
        Obj *o = n->obj;
        if (o->kind != 0x32 && o->kind != 0x33) {
            char buf[0x100];
            Path_StripExt(o, buf);
            if (strcmp(buf, name) == 0)
                return o;
        }
    }
    return 0;
}
