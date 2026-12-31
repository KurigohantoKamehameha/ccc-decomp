#include "game/ref.h"
#include "game/addr.h"

typedef void (*Callback)(void);
struct Callbacks { REF_OF(Callback) current[8]; int changed; REF_OF(Callback) next[8]; };
extern struct Callbacks D_08AF28BC;
extern int D_08AF2970;
extern int func_08985944(void);
extern void criCs_Enter(Addr);
extern void criCs_Leave(Addr);

void func_08985A54(void)
{
    int i;
    if (func_08985944() == 0)
        return;
    criCs_Enter(D_08AF2970);
    if (D_08AF28BC.changed == 1) {
        D_08AF28BC.changed = 0;
        for (i = 0; i < 8; i++)
            D_08AF28BC.current[i] = D_08AF28BC.next[i];
    }
    criCs_Leave(D_08AF2970);
    for (i = 0; i < 8; i++) {
        if (D_08AF28BC.current[i] != 0)
            D_08AF28BC.current[i]();
    }
}
