extern int D_08AF0CE0;
void EffectLists_Create(int);
void Slot_StopById(int);
void func_08947B3C(void);
void EffectSystem_CloseBattle(void);
void EffectSystem_OpenBattle(void)
{
    if (D_08AF0CE0 & 1) {
        EffectSystem_CloseBattle();
        D_08AF0CE0 |= 8;
        EffectLists_Create(1);
        Slot_StopById(0);
        D_08AF0CE0 &= ~0x40;
    }
    func_08947B3C();
}
