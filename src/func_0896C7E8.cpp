extern "C" {
#include "game/battle.h"
typedef struct Pad Pad;
extern Pad D_08B64380;
extern unsigned char D_08A2B658;
extern Task *func_088E11BC(void);
extern int func_088E12E4(Task *);
extern void Pad_Update(Pad *);
extern void func_0896C518(void);
extern void func_088EE6C0(void);
extern void Gfx_FlushDisplayLists(void);
extern void func_088E3178(void);
extern void func_0883FCB0(void);
extern void func_088E2CD4(void);
extern void Gfx_WaitVblank(unsigned char);

void func_0896C7E8(void)
{
    Task *t = func_088E11BC();
    if (func_088E12E4(t)) {
        Pad_Update(&D_08B64380);
        t->Update();
        func_0896C518();
        t->Draw();
        func_088EE6C0();
        Gfx_FlushDisplayLists();
        func_088E3178();
        func_0883FCB0();
        func_088E2CD4();
    } else {
        Battle *b = Battle_Get();
        if (b) {
            b->Update();
            b->Draw();
        }
        func_0883FCB0();
    }
    Gfx_WaitVblank(D_08A2B658);
}

}
