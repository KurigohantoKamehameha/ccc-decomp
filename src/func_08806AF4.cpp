extern "C" {
typedef struct Cfg { int v[7]; } Cfg;
typedef struct Save { char p[0x40]; Cfg cfg; char p5C[0xAC - 0x5C]; int lang; } Save;
extern Save g_Save;

int func_08806AF4(int id)
{
    if (id == -1) return -1;
    if (g_Save.lang == 1 && ((id >> 16) & 0xFFFF)) return (id >> 16) & 0xFFFF;
    return id & 0xFFFF;
}

}
