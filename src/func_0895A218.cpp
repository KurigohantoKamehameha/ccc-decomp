struct O { char pad[0x160]; int key; };
struct Slot { int id; O *o; float f; int x; Slot() : id(-1), o(0), f(-1.0f), x(-1) {} };
extern "C" Slot D_08B6CB00[1];
extern "C" int D_08B6CA70[1];
extern "C" int D_08A2B550;
extern "C" void func_08954C00(O *);
extern "C" void func_0895668C(int);
extern "C" void File_Free(int);
extern "C" void func_0895A218(void)
{
    int i;
    Slot *e;
    int j;
    for (i = 0, e = D_08B6CB00; i < 36; i++, e++) {
        if (e->o) {
            func_08954C00(e->o);
            *e = Slot();
        }
    }
    for (j = 0; j < D_08A2B550; j++) {
        if (D_08B6CA70[j]) {
            func_0895668C(D_08B6CA70[j]);
            File_Free(D_08B6CA70[j]);
            D_08B6CA70[j] = 0;
        }
    }
    D_08A2B550 = 0;
}
