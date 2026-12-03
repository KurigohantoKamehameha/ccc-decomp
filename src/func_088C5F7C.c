extern unsigned char D_08A29450;
extern char D_08B655D0[1];
typedef struct E { char p[0x2C]; unsigned char b; } E;
extern void func_088C6070(void *, int, unsigned char);
extern E *func_088C5F14(int, int);
void func_088C5F7C(int a, int b, unsigned char v)
{
    E *e;
    if (!D_08A29450) {
        func_088C6070(D_08B655D0, b, v);
    } else {
        e = func_088C5F14(a, b);
        if (e) e->b = v;
    }
}
