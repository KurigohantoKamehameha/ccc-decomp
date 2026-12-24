struct P { char p[0x10]; int f10; };
struct G { char p[0x49C]; unsigned char f49C; };
extern struct G g_MainMenu;
void LayoutSet_SetPriority(struct G *, int); void MainMenu_DrawWidgets(struct G *);
int MainMenu_DrawCallback(int z, struct P *p)
{
    struct G *g;
    if (!p) return -1;
    g = &g_MainMenu;
    if (g->f49C == 1) {
        LayoutSet_SetPriority(g, p->f10);
        MainMenu_DrawWidgets(g);
    }
    return 0;
}
