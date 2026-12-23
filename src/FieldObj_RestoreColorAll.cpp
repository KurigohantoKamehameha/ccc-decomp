#include "game/vec.h"

#ifdef __cplusplus
extern "C" {
#endif
typedef struct Obj { char pad[0xE8]; int id; int flags; int fF0; char pad2[0x120 - 0xF4]; char name[1]; } Obj;
typedef struct Node { Obj *obj; struct Node *next; } Node;
typedef struct Mgr { char pad[0x230]; Node head; } Mgr;
extern Mgr *g_FieldObjLists[];
extern const char D_089BDA84[1];
int strcmp(const char *, const char *);
void FieldObj_StartRestoreColor(Obj *, int);
void FieldObj_RestoreColorAll(void) {
    Node *n = 0; Obj *o = 0; int i;
    for (i = 0; i < 4; i++) {
        n = &g_FieldObjLists[i]->head; for (n = n->next; n != &g_FieldObjLists[i]->head; n = n->next) {
            o = n->obj;
            if (o && strcmp(o->name, D_089BDA84) != 0) FieldObj_StartRestoreColor(o, 0);
        }
    }
}
#ifdef __cplusplus
}
#endif
