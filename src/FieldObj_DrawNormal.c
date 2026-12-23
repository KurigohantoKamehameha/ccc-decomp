#include "game/field_obj_list.h"
#include "game/script.h"
#include "game/field_obj.h"
struct GameState {
    int f00;
    unsigned int flags;
};
extern struct GameState g_GameState;
extern Script g_FieldObjScripts[0x20];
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
        Script *s = &g_FieldObjScripts[i];
        if (s->file) {
            g_FieldObjScripts[i].regs[0] = 0;
            Script_RunAt(&g_FieldObjScripts[i], g_FieldObjScripts[i].frameCode);
        }
    }
    for (j = 0; j < 4; j++) {
        struct FieldObjNode *head = (struct FieldObjNode *)(g_FieldObjLists[j] + 0x230);
        struct FieldObjNode *n;
        for (n = head->next; n != (struct FieldObjNode *)(g_FieldObjLists[j] + 0x230); n = n->next) {
            struct FieldObj *o = n->obj;
            if ((o->flags & 0x10000) == 0) {
                if ((o->drawFlags & 1) == 0 && (o->drawFlags & 4) == 0 && (o->drawFlags & 8) == 0) {
                    FieldObj_Draw(o);
                }
            }
        }
    }
    for (k = 0; k < 0x20; k++) {
        Script *s = &g_FieldObjScripts[k];
        if (s->file) {
            g_FieldObjScripts[k].regs[0] = 1;
            Script_RunAt(&g_FieldObjScripts[k], g_FieldObjScripts[k].frameCode);
        }
    }
}
