extern "C" int Model_ShowShape(int, int, int, int);
extern "C" void Actor_ShowShape(int p0, int p1, int p2){ if (p1 == 0) { return; } Model_ShowShape((p0 + 1008), p1, ((p2 != 0) & 0xFF), (p0 + 1008)); return; }
