#include "game/field_obj.h"

extern "C" const char *D_08A29658;
extern "C" unsigned strlen(const char *);
extern "C" int strncmp(const char *, const char *, unsigned);

extern "C" int FieldObj_IsEnemyFlagObj(FieldObj *o)
{
    if (o) {
        const char *k = D_08A29658;
        if (strncmp(o->name2, k, strlen(k)) == 0)
            return 1;
    }
    return 0;
}
