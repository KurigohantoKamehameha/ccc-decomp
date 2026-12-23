extern int D_08AF0CE0;
void func_08955D9C(int);
void Slot_StopById(int);
void func_08947B3C(void);
void func_08956594(void);
void func_08956524(void)
{
    if (D_08AF0CE0 & 1) {
        func_08956594();
        D_08AF0CE0 |= 8;
        func_08955D9C(1);
        Slot_StopById(0);
        D_08AF0CE0 &= ~0x40;
    }
    func_08947B3C();
}
