extern "C" {
extern int g_EffectSystem;
void EffectLists_Destroy(int);
void Slot_StopById(int);
void EffectSystem_InitStub(void);

void EffectSystem_Close(void)
{
    if (g_EffectSystem & 4) {
        EffectLists_Destroy(0);
        Slot_StopById(0);
        g_EffectSystem &= ~4;
    }
    EffectSystem_InitStub();
}
}
