#include "game/funcs.h"
typedef struct Binder { int f0; void *data; unsigned int size; } Binder;
extern char D_089BE5C0[];
extern char D_089BE5E0[];
extern char D_089BE5E8[];
extern Binder *func_0890B188(void);
extern void func_0897A1B0(int (*)(int), char *);
extern void func_089701E4(int, char *, int, char *, unsigned int *);
extern void *Heap_NewTagged(void *, unsigned int, int, int, char *, int);
extern int func_08973ADC(int, char *, int, char *, void *, unsigned int, unsigned int *);
extern void func_0896F974(Binder *, unsigned int);
void Binder_Init(void)
{
    unsigned int size;
    unsigned int need;
    void *work;
    Binder *b = func_0890B188();
    int a = 0;
    int c = 0;
    char *n1 = D_089BE5C0;
    char *n2 = D_089BE5C0;
    func_0897A1B0(Dns_SetKey, D_089BE5E0);
    func_089701E4(a, n1, c, n2, &size);
    work = Heap_NewTagged(Heap_Get(3), size, 2, 0x10, D_089BE5E8, 0xB0);
    for (;;) {
        if (!func_08973ADC(a, n1, c, n2, work, size, &need))
            break;
    }
    Heap_Free(Heap_Get(3), work);
    size = need;
    b->data = Heap_New(Heap_Get(6), size, 3, 0x10, D_089BE5E8, 0xC7);
    b->size = size;
    func_0896F974(b, size);
}
