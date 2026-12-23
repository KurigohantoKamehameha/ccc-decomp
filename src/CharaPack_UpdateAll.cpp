struct E { int state; char pad[0xC0 - 4]; };
extern "C" E *D_08B64450; extern "C" void CharaPackEntry_Update(E *);
extern "C" void CharaPack_UpdateAll(void){ for (int i = 0; i < 50; i++) { E *e = &D_08B64450[i]; if (e->state == 1) CharaPackEntry_Update(e); } }
