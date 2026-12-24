#include "game/field_funcs.h"

extern "C" {
typedef struct T T;

struct T {
    char pad[0x200];
    unsigned char scriptFlag;
};

extern void Field_SetScriptFlag(unsigned char a)
{
    unsigned short new_var2;
    struct T *t = (T *)(Field_Get());
    unsigned char new_var;
    new_var = a;
    if (t) {
        new_var2 = new_var;
        t->scriptFlag = new_var2;
    }
}
}
