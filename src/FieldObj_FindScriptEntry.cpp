#include "game/script_state.h"
#include "game/field_obj_funcs.h"
#include "game/libc_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
typedef struct Sub80
{
    char pad00[8];
    int namesOffset;
} Sub80;

extern Script g_FieldObjScripts[0x20];

int FieldObj_FindScriptEntry(int unused, const char *name, int *outSlot, int *outIndex)
{
    int i = 0;
    Script *s = &g_FieldObjScripts[i];
    do {
        if (((Sub80 *)s->file)) {
            int j;
            int *p = (int *)(((char *)s->base) + ((Sub80 *)s->file)->namesOffset);
            for (j = 0; *p; j++) {
                if (strcmp(((char *)s->base) + *p, name) == 0) {
                    if (outSlot)
                        *outSlot = i;
                    if (outIndex)
                        *outIndex = j;
                    return 1;
                }
                p++;
            }
        }
        ++i;
        ++s;
    } while (i < 0x20);
    return 0;
}
#ifdef __cplusplus
}
#endif
