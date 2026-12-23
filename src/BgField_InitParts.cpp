extern "C" {

struct Slot { int state; char a; char b; char pad0[0x12]; int id; };
struct Bank { char pad0[8]; void *src; char pad1[8]; Slot *slots; };
struct Owner { char pad0[0xC]; Bank *bank; };
int DesignData_GetPartCount(void *);
int DesignData_GetPart(void *, int);

void BgField_InitParts(Owner *o)
{
    if (o->bank) {
        int n = DesignData_GetPartCount(o->bank->src);
        Slot *t = o->bank->slots;
        for (int i = 0; i < n; i++) {
            t[i].id = DesignData_GetPart(o->bank->src, i);
            t[i].state = 0;
            t[i].a = 0;
            t[i].b = 0;
        }
    }
}

}
