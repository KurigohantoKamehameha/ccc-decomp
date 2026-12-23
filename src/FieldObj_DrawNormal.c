#include "game/script.h"

struct FieldObj {
    char pad00[0xEC];
    unsigned int fEC;
    unsigned int fF0;
};
struct Node {
    struct FieldObj *obj;
    struct Node *next;
};
struct GameState {
    int f00;
    unsigned int flags;
};
extern struct GameState g_GameState;
extern Script D_08B65670[0x20];
extern char *g_FieldObjLists[4];
int Field_HasFlag(int);

void FieldObj_Draw(struct FieldObj *);
void FieldObj_DrawNormal(void) {
    int i, j, k;
    if (Field_HasFlag(0x1100)) {
        return;
    }
    if ((g_GameState.flags & 0x10) == 0) {
        return;
    }
    for (i = 0; i < 0x20; i++) {
        Script *s = &D_08B65670[i];
        if (s->file) {
            D_08B65670[i].regs[0] = 0;
            Script_RunAt(&D_08B65670[i], D_08B65670[i].frameCode);
        }
    }
    for (j = 0; j < 4; j++) {
        struct Node *head = (struct Node *)(g_FieldObjLists[j] + 0x230);
        struct Node *n;
        for (n = head->next; n != (struct Node *)(g_FieldObjLists[j] + 0x230); n = n->next) {
            struct FieldObj *o = n->obj;
            if ((o->fEC & 0x10000) == 0) {
                if ((o->fF0 & 1) == 0 && (o->fF0 & 4) == 0 && (o->fF0 & 8) == 0) {
                    FieldObj_Draw(o);
                }
            }
        }
    }
    for (k = 0; k < 0x20; k++) {
        Script *s = &D_08B65670[k];
        if (s->file) {
            D_08B65670[k].regs[0] = 1;
            Script_RunAt(&D_08B65670[k], D_08B65670[k].frameCode);
        }
    }
}
