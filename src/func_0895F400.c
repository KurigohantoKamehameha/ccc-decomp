typedef struct V3 { float x, y, z; } V3;
typedef struct Info {
    int f0; int f4; int f8; int fC;
    unsigned char on0; char pad0[3];
    char data[0x30];
    int f44;
    unsigned char on1; char pad1[3];
    int f4C;
    V3 a; V3 b;
    unsigned char on2; char pad2[3];
    V3 c;
    int on3;
} Info;
typedef struct GS { char pad[0x34]; int on; int f38; int f3C; int f40; } GS;
typedef struct X { int on; int f4; char data[0x30]; } X;
typedef struct O { char pad[0xA4]; int on; char pad1[8]; V3 a; char pad2[4]; V3 b; char pad3[4]; int fD0; char pad4[0x104 - 0xD4]; V3 c; } O;
extern GS g_GameState;
int func_08966098(int, Info *);
X *func_0893CB60(void);
void *memcpy(void *, const void *, unsigned int);
void func_0895F400(O *o, int id)
{
    Info info;
    X *x;
    if (!func_08966098(id, &info)) return;
    if (info.on0) {
        g_GameState.on = info.on0;
        g_GameState.f38 = info.f4;
        g_GameState.f3C = info.f8;
        g_GameState.f40 = info.fC;
    }
    if (info.on1 && (x = func_0893CB60()) != 0) {
        x->on = info.on1;
        x->f4 = info.f44;
        memcpy(x->data, info.data, sizeof(x->data));
    }
    if (info.on2) {
        o->on = info.on2;
        o->a.x = info.a.x;
        o->a.y = info.a.y;
        o->a.z = info.a.z;
        o->b.x = info.b.x;
        o->b.y = info.b.y;
        o->b.z = info.b.z;
        o->fD0 = info.f4C;
    }
    if (info.on3) {
        o->c.x = info.c.x;
        o->c.y = info.c.y;
        o->c.z = info.c.z;
    }
}
