extern "C" int Chara_GetKind();
extern "C" int Actor_GetCollisionNode(void){ int r0 = Chara_GetKind(); if (r0 != 0x2) { return 0x2; } return 0x384; }
