struct E { char p0[8]; int pos; char p1[0x18 - 0xC]; int f18; char p2[0x44 - 0x1C]; int base; char p3[0x50 - 0x48]; char buf[0x28]; char p4[0xE0 - 0x78]; };
struct O { char p[0x7C]; E *e; };
extern "C" void *memset(void *, int, unsigned int);
extern "C" void Script_PrepareSubAt(O *o, int i, int d)
{
    E *p = &o->e[i];
    p->pos = o->e[i].base + d;
    memset(o->e[i].buf, 0, 0x28);
    o->e[i].f18 = 0;
}
