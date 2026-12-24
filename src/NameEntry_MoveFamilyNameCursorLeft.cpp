#include "game/name_entry.h"
#include "game/name_entry_funcs.h"
#include "game/se_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
void NameEntry_MoveFamilyNameCursorLeft(NameEntry *entry)
{
    int temp_a0;

    if (entry->familyCursor >= 0) {
        Se_Play(0xA);
        temp_a0 = entry->familyCursor - 1;
        entry->familyCursor = temp_a0;
        if (temp_a0 < 0) {
            entry->familyCursor = 0;
        }
    }
}

#ifdef __cplusplus
}
#endif
