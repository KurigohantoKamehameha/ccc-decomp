#include "game/bg_field.h"

extern "C" {

struct Slot { int state; char a; char b; char pad0[0x12]; int id; };
struct Bank { char pad0[8]; void *src; char pad1[8]; Slot *slots; };

int DesignData_GetPartCount(void *);
int DesignData_GetPart(void *, int);

void BgField_InitParts(BgField *o)
{
    if (((Bank *)o->map)) {
        int n = DesignData_GetPartCount(((Bank *)o->map)->src);
        Slot *t = ((Bank *)o->map)->slots;
        for (int i = 0; i < n; i++) {
            t[i].id = DesignData_GetPart(((Bank *)o->map)->src, i);
            t[i].state = 0;
            t[i].a = 0;
            t[i].b = 0;
        }
    }
}

}
