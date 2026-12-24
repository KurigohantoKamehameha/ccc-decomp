typedef struct Pair { unsigned char a, b; } Pair;
typedef struct O { char p[0x85C]; char m85C[0x870 - 0x85C]; Pair cur; } O;
extern O *g_OptionMenu;
extern void OptionMenu_SetParam(void *, Pair *);
void OptionMenu_Start(void)
{
    Pair p;
    if (g_OptionMenu) {
        p.a = g_OptionMenu->cur.a;
        p.b = g_OptionMenu->cur.b;
        p.a = 1;
        OptionMenu_SetParam(g_OptionMenu->m85C, &p);
    }
}
