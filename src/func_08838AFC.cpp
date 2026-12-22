extern "C" {
extern unsigned char D_08A28460;
int func_088285D0(int, int, int, int);
struct Battle;
extern Battle *g_Battle;
void func_0883E224(Battle *, int, int);
const char *ChaData_Text0(int);
const char *ChaData_Text1(int);
int strcmp(const char *, const char *);
void Flag_Split(unsigned, int *, int *);
void func_08843434(void *, int);
}
struct Group { unsigned int flags[3]; };
struct Unit { int f0; char p[0x178]; int f17C; Group groups[7]; int a1D4[7][35], a5A8[7][35], a97C[7][35], aD50[7][35];
    void Done() { f17C = 0; func_08843434(this, 4); }
    void Clear(int j) { int word, bit; Flag_Split(j, &word, &bit); groups[0].flags[word] &= ~(1 << bit); aD50[0][j] = 0; a97C[0][j] = 0; a5A8[0][j] = 0; a1D4[0][j] = 0; }
};
struct Slot { int a, b, c, d, e; };
struct Hud { char p[0x898]; Slot slots[2];
    void Set(int i) { slots[i].b = -1; slots[i].c = 0; slots[i].d = 2; }
    Slot *At(int i) { Slot *s = slots; s += i; return s; }
    void Reset() { for (int i = 0; i < 2; i++) { if (slots[i].d != -1 && slots[i].a != -1) Set(i); } } };
struct Units { Unit *me, *foe, *c, *d; };
struct Battle { char p[0xF4]; Units u; char q[0x2DC]; Hud *hud; };
extern "C" {
void func_08857ABC(Hud *, const char *, int);
void func_08841760(Unit *, int);
void func_08838AFC(Battle *b)
{
    D_08A28460 = 1;
    Units *u = &b->u;
    int id = func_088285D0(u->foe->f0, 10, 1, 0);
    if (id != -1) {
        func_0883E224(g_Battle, 1, id);
        int diff = strcmp(ChaData_Text0(id), ChaData_Text1(id)) != 0;
        func_08857ABC(b->hud, ChaData_Text1(id), diff);
        for (int i = 0; i < 2; i++) {
            if (b->hud->At(i)->d != -1 && b->hud->At(i)->a != -1)
                b->hud->Set(i);
        }
        func_08841760(u->me, 0);
        u->me->Clear(0x18);
        u->me->Clear(0x16);
        u->foe->Done();
    }
}
}
