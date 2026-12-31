#include "game/ref.h"
#include "game/addr.h"

struct Library { int f00, f04, f08; char pad0C[0xC]; int f18, f1C, f20; char pad24[0x18]; int f3C; };
extern REF(struct Library) D_08AF0D30;
extern int D_08AF0D34;
extern int func_08971DA0(void);
extern void func_0896EDEC(Addr);
extern int func_08973D34(Addr, Addr, int);
extern void func_08973F54(void);
extern void func_0896F450(void);

void func_0896F7D4(void)
{
    if (D_08AF0D30 == 0)
        return;
    func_08971DA0();
    if (D_08AF0D30->f08 != 0)
        func_0896EDEC(D_08AF0D30->f08);
    func_08973D34(0, 0, 0);
    D_08AF0D30->f04 = 0;
    D_08AF0D30->f18 = 0;
    D_08AF0D30->f20 = 0;
    D_08AF0D30->f3C = 0;
    D_08AF0D30 = 0;
    D_08AF0D34 = 0;
    func_08973F54();
    func_0896F450();
}
