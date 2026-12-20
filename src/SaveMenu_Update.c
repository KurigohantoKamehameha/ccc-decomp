typedef struct O { char p[0x2A4]; int mode; } O;
extern void func_0889BD1C(O *);
extern void func_0889C55C(O *);
extern void func_0889B4CC(O *);
void SaveMenu_Update(O *o)
{
    int m = o->mode;
    if (m == 1) func_0889BD1C(o);
    else if (m == 0) func_0889C55C(o);
    else if (m == 2) func_0889B4CC(o);
}
