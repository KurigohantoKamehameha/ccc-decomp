extern "C" void *D_08B65510;
extern "C" void Osioki_ToggleLayoutFlags(void *, unsigned char);
extern "C" void Osioki_ShowLayouts(unsigned char a){ if (D_08B65510) Osioki_ToggleLayoutFlags(D_08B65510, a); }
