struct G { int f0, f4, f8, fC, f10, f14, f18; };
extern "C" G g_GameState;
extern "C" char D_08A20338[];
extern "C" void *Mem_New(unsigned int);
struct T;
extern "C" void func_0893AE60(T *, int, int, int);
extern "C" void func_0893B054(T *, char *);
struct T {
    char pad[0x140];
    T(int a, int b, int c) { func_0893AE60(this, a, b, c); }
    static void *operator new(unsigned int n) { return Mem_New(n); }
};
struct O { char pad[0x78]; T *f78; };
extern "C" void FieldScene_Open(O *o)
{
    g_GameState.f18 = g_GameState.f8 != -1 ? g_GameState.f8 : 0x47;
    T *t = new T(0x20, 1, 1);
    o->f78 = t;
    if (t) func_0893B054(t, D_08A20338);
}
