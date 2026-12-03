extern "C" {
typedef struct Cfg { int v[7]; } Cfg;
typedef struct Save { char p[0x40]; Cfg cfg; char p5C[0xAC - 0x5C]; int lang; } Save;
extern Save g_Save;
extern void func_08806F90(Cfg *);

void Config_SetDefaults(void)
{
    Cfg c;
    func_08806F90(&c);
    g_Save.cfg = c;
}

}
