extern "C" int D_08B69BC0[];
extern "C" void TexBank_SetSlot(int i, int v){ if (i != -1 && i >= 0 && i < 0x400) D_08B69BC0[i] = v; }
