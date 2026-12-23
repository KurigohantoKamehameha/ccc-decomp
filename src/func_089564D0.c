extern int D_08AF0CE0;
void func_08955DE0(int);
void Slot_StopById(int);
void func_08947B3C(void);
void func_089564D0(void)
{
    if (D_08AF0CE0 & 4) {
        func_08955DE0(0);
        Slot_StopById(0);
        D_08AF0CE0 &= ~4;
    }
    func_08947B3C();
}
