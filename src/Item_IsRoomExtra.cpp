extern "C" int D_089A7A60[1];
extern "C" int D_089A7A64[1];
extern "C" int Item_IsRoomExtra(int a, int b, int w){ int k = (a << 16) | b; if (w == 0) { for (unsigned i = 0; i < 1; i++) if (D_089A7A60[i] == k) return 1; return 0; } if (w == 1) { for (unsigned i = 0; i < 1; i++) if (D_089A7A64[i] == k) return 1; } return 0; }
