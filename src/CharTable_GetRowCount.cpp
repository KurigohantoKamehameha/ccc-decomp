#include "game/char_table.h"

extern "C" int CharTable_GetRowCount(CharTable *charTable)
{
    return charTable->count;
}
