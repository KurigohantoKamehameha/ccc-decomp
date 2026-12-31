#include "game/ref.h"

struct Column { char pad00[8]; unsigned char hasDefault, hasRows; unsigned short offset; char pad0C[0xC]; unsigned long long value; char pad20[8]; };
struct Table { char pad00[0x24]; REF(unsigned char) rows; char pad28[6]; unsigned short rowSize; unsigned rowCount; REF(struct Column) columns; };

unsigned long long func_089866EC(struct Table *table, unsigned row, int index)
{
    unsigned long long value = 0;
    struct Column *column = &table->columns[index];
    if (column->hasRows != 0 && row < table->rowCount) {
        unsigned char *p = table->rows + table->rowSize * row + column->offset;
        return ((unsigned long long)p[0] << 56) | ((unsigned long long)p[1] << 48) | ((unsigned long long)p[2] << 40) | ((unsigned long long)p[3] << 32)
            | ((unsigned long long)p[4] << 24) | ((unsigned long long)p[5] << 16) | ((unsigned long long)p[6] << 8) | (unsigned long long)p[7];
    }
    if (column->hasDefault != 0)
        value = column->value;
    return value;
}
