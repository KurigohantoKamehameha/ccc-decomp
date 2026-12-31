#include "game/ref.h"

struct Column { int name; char pad04[5]; unsigned char used; char pad0A[0x1E]; };
struct Table { char pad00[0x34]; REF(struct Column) columns; };
extern int func_0898751C(int);

int func_08987BA8(struct Table *table, unsigned count)
{
    int total = 0;
    unsigned i;
    struct Column *columns = table->columns;
    for (i = 0; i < count; i++) {
        if (columns[i].used != 0)
            total += func_0898751C(columns[i].name);
    }
    return total;
}
