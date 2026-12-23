extern "C" int Actor_GetAccessoryFlags();
extern "C" int Actor_HasAccessory(int p0){ if (p0 == 0) { return 0; } int r0 = Actor_GetAccessoryFlags(); if ((r0 & 0x1) == 0) { return 0; } return 0x1; }
