extern int D_08AF0CE0;
void EffectLists_Create(int);
void Slot_StopById(int);
void func_08947B3C(void);
void EffectSystem_Close(void);
void EffectSystem_Open(void)
{
    if (D_08AF0CE0 & 1) {
        EffectSystem_Close();
        D_08AF0CE0 |= 4;
        EffectLists_Create(0);
        Slot_StopById(0);
    }
    func_08947B3C();
}
