struct F { char p[0x50]; int f50; };
struct BG { char p[0x1A4]; int f1A4; int f1A8; };
struct F *Field_Get(void); struct BG *BgField_Get(void); int func_0896B124(int); int func_0896B24C(int); int func_0896AABC(int); int func_0896AAFC(int); void func_089594B8(void); void func_08959360(void);
void func_089593AC(void){ int k = Field_Get()->f50; struct BG *bg = BgField_Get(); int id = k; if (func_0896B124(k) || func_0896B24C(id)) { if (bg) { int v = bg->f1A4; if (v == -1) { func_089594B8(); func_08959360(); } else if (v != func_0896AAFC(id)) { func_089594B8(); func_08959360(); } } } else { bg = BgField_Get(); if (bg) { int v = bg->f1A8; if (v == -1) { func_089594B8(); func_08959360(); } else if (v != func_0896AABC(k)) { func_089594B8(); func_08959360(); } } } }
