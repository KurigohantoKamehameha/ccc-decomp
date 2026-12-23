#include "game/model.h"

extern "C" {
typedef struct Ent { char name[0x3C]; } Ent;
typedef struct Tbl { char p[0x10]; int n; Ent *e; } Tbl;

extern int strcmp(const char *, const char *);
int Model_FindShape(Model *o, const char *name)
{
    int r = -1;
    int i;
    if (((Tbl *)o->data) && ((Tbl *)o->data)->e) {
        for (i = 0; i < ((Tbl *)o->data)->n; i++) {
            if (strcmp(((Tbl *)o->data)->e[i].name, name) == 0) {
                r = i;
                break;
            }
        }
    }
    return r;
}

}
