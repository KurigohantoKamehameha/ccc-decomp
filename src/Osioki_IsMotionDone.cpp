extern "C" int D_08B65510;
extern "C" int Osioki_IsHpMotionDone(int);
extern "C" int Osioki_IsMotionDone(void){ if (!(D_08B65510 != 0)) { return 0x1; } int r0 = Osioki_IsHpMotionDone(D_08B65510); return r0; }
