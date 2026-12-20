struct S { char pad[0x34]; unsigned char v; };
extern "C" S* D_08A28B10;
extern "C" void InfoMatPop_Close(void){ if (D_08A28B10) { D_08A28B10->v = 1; D_08A28B10 = 0; } }
