extern int g_EffectSystem;
void EffectLists_Destroy(int);
void Slot_StopById(int);
void func_08947B3C(void);
void EffectSystem_CloseBattle(void)
{
    if (g_EffectSystem & 8) {
        EffectLists_Destroy(1);
        Slot_StopById(0);
        g_EffectSystem &= ~8;
    }
    func_08947B3C();
}
