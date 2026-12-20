typedef struct L { int a; void *h; } L;
typedef struct T { char p[0x48]; L *l; char p4C[4]; char m50[0xBC - 0x50]; int mode; } T;
extern void func_088E4AC0(void *, float, float, int);
extern void func_088BF7C4(T *);
extern void func_088BF34C(T *);
extern void MenuIndicator_Draw(void *);
extern void func_088BE248(T *);
void func_088BE1C8(T *t)
{
    int m;
    func_088E4AC0(t->l->h, 0.0f, 0.0f, 0);
    m = t->mode;
    if (m < 2) {
        if (m > 0) func_088BF7C4(t);
    } else if (m < 3) {
        func_088BF34C(t);
    }
    MenuIndicator_Draw(t->m50);
    func_088BE248(t);
}
