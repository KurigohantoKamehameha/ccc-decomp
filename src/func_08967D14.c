typedef struct O { char p[0x1F8]; int fade; int white; } O;
extern void func_0895C270(unsigned int, unsigned int, int);
void func_08967D14(O *o)
{
    int t = o->fade;
    if (t > 0) {
        if (!o->white) {
            func_0895C270(0xFF000000, 0, t);
            return;
            return;
        }
        func_0895C270(0xFFFFFFFF, 0xFFFFFF, t);
    }
}
