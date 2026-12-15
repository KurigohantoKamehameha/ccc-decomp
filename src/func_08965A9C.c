typedef struct G2 { char pad[0x1C]; int f1C; } G2;
extern G2 g_GameState;
extern char D_08A201E0[];
extern char **D_08A2B5F8;
int sprintf(char *, const char *, ...);
char *strcpy(char *, const char *);
char *func_088DFB5C(char *, int, short, int, float);
int func_08965A9C(int id, int slot, int a, int b)
{
    char buf[0x100];
    sprintf(buf, D_08A201E0, g_GameState.f1C, id);
    D_08A2B5F8[slot] = func_088DFB5C(buf, a, b, 0, 0.1f);
    if (D_08A2B5F8[slot] == 0) return 0;
    strcpy(D_08A2B5F8[slot] + 4, buf);
    return 1;
}
