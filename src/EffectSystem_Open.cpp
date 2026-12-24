extern "C" {
extern int g_EffectSystem;
void EffectLists_Create(int);
void Slot_StopById(int);
void EffectSystem_InitStub(void);
void EffectSystem_Close(void);

void EffectSystem_Open(void)
{
    if (g_EffectSystem & 1) {
        EffectSystem_Close();
        g_EffectSystem |= 4;
        EffectLists_Create(0);
        Slot_StopById(0);
    }
    EffectSystem_InitStub();
}
}
