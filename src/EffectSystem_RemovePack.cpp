extern "C" int g_EffectSystem;
extern "C" int Slot_StopById(int, int);

extern "C" void EffectSystem_RemovePack(int p0)
{
    if ((g_EffectSystem & 0x1) == 0) {
        return;
    }
    if (p0 == 0) {
        return;
    }
    Slot_StopById(p0, (g_EffectSystem & 0x1));
    return;
}
