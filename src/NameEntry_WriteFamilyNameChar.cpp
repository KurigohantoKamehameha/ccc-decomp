#include "game/name_entry.h"
#include "game/name_entry_funcs.h"
#include "game/se_funcs.h"
#include "game/se_ids.h"

extern "C" {
void NameEntry_WriteFamilyNameChar(NameEntry *entry, const char *character)
{
    if (!character)
        return;
    int next = entry->familyCursor + 1;
    if (next == 4)
        entry->edited = 1;
    else if (next > 4)
        return;
    NameEntryParams values;
    Se_Play(SE_ENTER_CHAR);
    values.index = entry->params.index;
    int aI = 0;
    do {
        values.givenName[aI] = entry->params.givenName[aI];
        aI++;
    } while (aI < 12);
    for (int aI = 0; aI <= 11; aI++)
        values.familyName[aI] = entry->params.familyName[aI];
    for (int aI = 0; aI <= 11; ++aI)
        values.nickName[aI] = entry->params.nickName[aI];
    values.tableColumn = entry->params.tableColumn;
    values.tableRow = entry->params.tableRow;
    next = 2 * entry->familyCursor;
    values.familyName[next] = character[0];
    values.familyName[next + 1] = character[1];
    ++entry->familyCursor;
    NameEntry_SetParam((NameEntryView *)&entry->state, (NameRequest *)&values);
}
}
