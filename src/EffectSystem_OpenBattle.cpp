extern "C" {
extern int g_EffectSystem;
void EffectLists_Create(int);
void Slot_StopById(int);
void EffectSystem_InitStub(void);
void EffectSystem_CloseBattle(void);

void EffectSystem_OpenBattle(int arg0, int arg1, int arg2, int arg3)
{
    if (g_EffectSystem & 1) {
        EffectSystem_CloseBattle();
        g_EffectSystem |= 8;
        EffectLists_Create(1);
        Slot_StopById(0);
        g_EffectSystem &= ~0x40;
    }
    EffectSystem_InitStub();
}
}
