extern "C" int D_08AF0CE0;
extern "C" int Slot_StopById(int, int);
extern "C" void EffectSystem_RemovePack(int p0){ if ((D_08AF0CE0 & 0x1) == 0) { return; } if (p0 == 0) { return; } Slot_StopById(p0, (D_08AF0CE0 & 0x1)); return; }
