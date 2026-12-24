#include "game/field_obj.h"

extern "C" const char *D_08A2964C;
extern "C" unsigned strlen(const char *);
extern "C" int strncmp(const char *, const char *, unsigned);

extern "C" int FieldObj_IsTrap(FieldObj *o)
{
    if (o) {
        const char *k = D_08A2964C;
        if (strncmp(o->name, k, strlen(k)) == 0)
            return 1;
    }
    return 0;
}
