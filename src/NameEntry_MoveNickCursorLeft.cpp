#include "game/name_entry.h"
#include "game/name_entry_funcs.h"
#include "game/se_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
void NameEntry_MoveNickCursorLeft(NameEntry *entry)
{
    int temp_a0;

    if (entry->nickCursor >= 0) {
        Se_Play(0xA);
        temp_a0 = entry->nickCursor - 1;
        entry->nickCursor = temp_a0;
        if (temp_a0 < 0) {
            entry->nickCursor = 0;
        }
    }
}

#ifdef __cplusplus
}
#endif
