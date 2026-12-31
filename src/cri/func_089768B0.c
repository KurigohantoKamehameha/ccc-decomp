#include "game/ref.h"
#include "game/addr.h"
#include "game/unsized.h"
typedef void (*Method)(void *);
struct Object { REF(REF_OF(Method)) table; };
extern REF(struct Object) D_08AF113C[UNSIZED];
extern REF(struct Object) D_08AF1140[UNSIZED];
extern REF(struct Object) D_08AF1144[UNSIZED];
extern REF(void) D_08AF1138[UNSIZED];
extern char D_08AF1168[0xFC];
extern int D_08AF1134;
extern void func_08977070(void *);
extern void *memset(void *, int, UAddr);

int func_089768B0(void)
{
    int i;
    for (i = 0; i < 1; i++) {
        if (D_08AF113C[i] != 0) {
            D_08AF113C[i]->table[0](D_08AF113C[i]);
            D_08AF113C[i] = 0;
        }
        if (D_08AF1140[i] != 0) {
            D_08AF1140[i]->table[0](D_08AF1140[i]);
            D_08AF1140[i] = 0;
        }
        if (D_08AF1144[i] != 0) {
            D_08AF1144[i]->table[0](D_08AF1144[i]);
            D_08AF1144[i] = 0;
        }
        if (D_08AF1138[i] != 0) {
            func_08977070(D_08AF1138[i]);
            D_08AF1138[i] = 0;
        }
    }
    memset(D_08AF1168, 0, 0xFC);
    D_08AF1134 = 0;
    return 0;
}
