#ifdef __cplusplus
extern "C" {
#endif
typedef struct Save { int f00, f04, f08; char pad[0x18]; int f24; } Save;
extern Save g_Save;
extern char D_08A29678[1], D_08A29688[1], D_08A29698[1], D_08A296AC[1], D_08A296C0[1], D_08A296D4[1];
int func_088E0DEC(void *, const char *, unsigned char);
static inline int HasFlag(void *v, const char *s, unsigned char n) { return func_088E0DEC(v, s, n); }

int func_088E0E7C(void *v) {
    switch (g_Save.f08) {
    case 0: if (HasFlag(v, D_08A29678, 4)) return 4; break;
    case 1: if (HasFlag(v, D_08A29688, 4)) return 4; break;
    }
    switch (g_Save.f24) {
    case 0x11: if (HasFlag(v, D_08A29698, 5)) return 5; break;
    case 0x12: if (HasFlag(v, D_08A296AC, 5)) return 5; break;
    case 0x13: if (HasFlag(v, D_08A296C0, 5)) return 5; break;
    case 0x14: if (HasFlag(v, D_08A296D4, 4)) return 5; break;
    }
    return 3;
}
#ifdef __cplusplus
}
#endif
