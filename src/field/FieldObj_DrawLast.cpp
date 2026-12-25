#include "game/save.h"
#include "game/field_obj_funcs.h"
#include "game/game_flags.h"
#include "game/field_obj_globals.h"

#ifdef __cplusplus
extern "C" {
#endif

void FieldObj_DrawLast(void)
{
    int *listPtr;
    int drawFlags;
    int index;
    void *head;
    void *fieldObj;
    void *node;

    if ((Field_HasFlag(0x1100) == 0) && (g_GameState.flags & GAME_FIELD_ACTIVE)) {
        index = 0;
        listPtr = &g_FieldObjLists;
        do {
            head = *listPtr + 0x230;
            node = (*(void **)((char *)head + 4));
            if (node != head) {
                do {
                    fieldObj = (*(void **)((char *)node + 0));
                    if (!((*(int *)((char *)fieldObj + 0xEC)) & 0x10000)) {
                        drawFlags = (*(int *)((char *)fieldObj + 0xF0));
                        if (!(drawFlags & 1) && (drawFlags & 8)) {
                            FieldObj_Draw(fieldObj);
                        }
                    }
                    node = (*(void **)((char *)node + 4));
                } while (node != (*listPtr + 0x230));
            }
            index += 1;
            listPtr += 1;
        } while (index < 4);
    }
}

#ifdef __cplusplus
}
#endif
