extern int D_08AF0CE0;
void EffectLists_Destroy(int);
void Slot_StopById(int);
void func_08947B3C(void);
void EffectSystem_CloseBattle(void)
{
    if (D_08AF0CE0 & 8) {
        EffectLists_Destroy(1);
        Slot_StopById(0);
        D_08AF0CE0 &= ~8;
    }
    func_08947B3C();
}
