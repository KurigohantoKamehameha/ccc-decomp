typedef struct O { char pad[0x4C]; unsigned char done; } O;
typedef struct GS { char pad[0x30]; int day; } GS;
extern GS g_GameState;
extern char D_08A21108[1];
void *memset(void *, int, unsigned int);
int sprintf(char *, const char *, ...);
void func_089158C4(char *);
int func_08957470(void);
void func_0895748C(int);
void func_0896C018(O *o)
{
    if (!o->done) {
        char buf[0x80];
        int v = g_GameState.day;
        memset(buf, 0, sizeof(buf));
        sprintf(buf, D_08A21108, v);
        func_089158C4(buf);
        func_0895748C(func_08957470());
        o->done = 1;
    }
}
