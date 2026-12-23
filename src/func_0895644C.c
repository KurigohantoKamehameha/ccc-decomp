extern int D_08AF0CE0;
void func_08955D9C(int);
void Slot_StopById(int);
void func_08947B3C(void);
void func_089564D0(void);
void func_0895644C(void)
{
    if (D_08AF0CE0 & 1) {
        func_089564D0();
        D_08AF0CE0 |= 4;
        func_08955D9C(0);
        Slot_StopById(0);
    }
    func_08947B3C();
}
