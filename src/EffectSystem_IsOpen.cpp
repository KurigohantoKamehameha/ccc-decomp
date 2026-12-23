extern "C" int D_08AF0CE0;
extern "C" int EffectSystem_IsOpen(void){ if ((D_08AF0CE0 & 0x1) == 0) { return 0; } if ((D_08AF0CE0 & 0x4) == 0) { return 0; } return 0x1; }
