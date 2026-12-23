#include "game/funcs.h"
#include "game/save.h"
extern void *func_08823EF8(int);
extern void func_088240A4(int);
extern void func_08824088(void);
void Save_SetServant(int id)
{
    Save *s = &g_Save;
    s->f24 = id;
    s->f38 = id;
    void *p = func_08823EF8(id);
    ServantParam_Copy(s->servantParam, p, s->servant);
    func_088240A4(s->servant);
    func_08824088();
}
