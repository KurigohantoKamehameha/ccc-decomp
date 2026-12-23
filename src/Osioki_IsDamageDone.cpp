extern "C" int D_08B65510;
extern "C" int Osioki_IsDamageMotionDone(int);
extern "C" int Osioki_IsDamageDone(void){ if (!(D_08B65510 != 0)) { return 0x1; } int r0 = Osioki_IsDamageMotionDone(D_08B65510); return r0; }
