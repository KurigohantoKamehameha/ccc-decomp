typedef struct A { int f0; int f4; char data[0x30]; } A;
typedef struct B { int f0; float f4; float f8; int fC; int f10; int f14; int f18; float f1C; float f20; } B;
typedef struct C { int f0; int f4; float f8; float fC; int f10; } C;
typedef struct G { char p0[0x34]; int f34; int f38; int f3C; int f40; } G;
typedef struct Bk {
    int b0; float b4; float b8; int bC; int b10; int b14; int b18; float b1C; float b20;
    int c0; int c4; float c8; float cC; int c10;
    int g34; int g38; int g3C; int g40;
} Bk;
extern Bk D_08B6CD78;
extern A D_08B6CD40;
extern G g_GameState;
A *func_0893CB60(void);
B *func_08961C20(void);
C *func_08961BE4(void);
void *memcpy(void *, const void *, unsigned int);
void func_0895C2C4(unsigned char restore)
{
    A *a = func_0893CB60();
    B *b = func_08961C20();
    C *c = func_08961BE4();
    if (!restore) {
        D_08B6CD78.b0 = b->f0;
        D_08B6CD78.b4 = b->f4;
        D_08B6CD78.b8 = b->f8;
        D_08B6CD78.bC = b->fC;
        D_08B6CD78.b10 = b->f10;
        D_08B6CD78.b14 = b->f14;
        D_08B6CD78.b1C = b->f1C;
        D_08B6CD78.b20 = b->f20;
        D_08B6CD78.c0 = c->f0;
        D_08B6CD78.c4 = c->f4;
        D_08B6CD78.c8 = c->f8;
        D_08B6CD78.cC = c->fC;
        D_08B6CD78.c10 = c->f10;
        D_08B6CD78.g34 = g_GameState.f34;
        D_08B6CD78.g38 = g_GameState.f38;
        D_08B6CD78.g3C = g_GameState.f3C;
        D_08B6CD78.g40 = g_GameState.f40;
        D_08B6CD40.f0 = a->f0;
        D_08B6CD40.f4 = a->f4;
        memcpy(D_08B6CD40.data, a->data, sizeof(a->data));
    } else {
        a->f0 = D_08B6CD40.f0;
        a->f4 = D_08B6CD40.f4;
        b->f0 = D_08B6CD78.b0;
        b->f4 = D_08B6CD78.b4;
        b->f8 = D_08B6CD78.b8;
        b->fC = D_08B6CD78.bC;
        b->f10 = D_08B6CD78.b10;
        b->f14 = D_08B6CD78.b14;
        b->f1C = D_08B6CD78.b1C;
        b->f20 = D_08B6CD78.b20;
        c->f0 = D_08B6CD78.c0;
        c->f4 = D_08B6CD78.c4;
        c->f8 = D_08B6CD78.c8;
        c->fC = D_08B6CD78.cC;
        c->f10 = D_08B6CD78.c10;
        g_GameState.f34 = D_08B6CD78.g34;
        g_GameState.f38 = D_08B6CD78.g38;
        g_GameState.f3C = D_08B6CD78.g3C;
        g_GameState.f40 = D_08B6CD78.g40;
    }
}
