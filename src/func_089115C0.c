struct E { char p[0x14]; int f14; char q[0x28 - 0x18]; unsigned char f28; char r[3]; };
extern struct E *D_08A29A98;
int func_089115C0(int key){ int i; int r = -1; for (i = 0; i < 32; i++) { if (D_08A29A98[i].f28 && D_08A29A98[i].f14 == key) { r = i; break; } } return r; }
