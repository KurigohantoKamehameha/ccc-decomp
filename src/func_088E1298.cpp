struct Obj { char pad[0x48]; int state; int pad2; char sub[1]; };
extern "C" void Surface_SetResource(void*, int);
extern "C" void func_0896C314(int);
extern "C" void Se_Play(int);
extern "C" void func_088E1298(Obj* o, int skip){ if (!skip) Surface_SetResource(o->sub, 0x1340059); o->state = 1; func_0896C314(1); Se_Play(7); }
