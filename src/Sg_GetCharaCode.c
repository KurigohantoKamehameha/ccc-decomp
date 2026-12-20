struct G5 { char p[0x38]; int f38; };
extern struct G5 g_Save;
extern char D_089B9B38[1], D_089B9B34[1], D_089B9B30[1], D_089B9B2C[1], D_089B9B28[1], D_089B9B24[1], D_089B9B14[1], D_089B9B18[1], D_089B9B1C[1], D_089B9B20[1], D_089B9B10[1], D_089B9B0C[1];
int Sg_IsUnlocked(int, int, int, int);
char *Sg_GetCharaCode(int a, int k, int c, int d){ char *r; if (!Sg_IsUnlocked(a, k, c, d)) return 0; r = 0; switch (k) { case 8: r = D_089B9B0C; break; case 7: r = D_089B9B10; break; case 6: switch (g_Save.f38) { case 0x11: r = D_089B9B14; break; case 0x12: r = D_089B9B18; break; case 0x13: r = D_089B9B1C; break; case 0x14: r = D_089B9B20; break; } break; case 5: r = D_089B9B24; break; case 4: r = D_089B9B28; break; case 3: r = D_089B9B2C; break; case 2: r = D_089B9B30; break; case 1: r = D_089B9B34; break; case 0: r = D_089B9B38; break; } return r; }
