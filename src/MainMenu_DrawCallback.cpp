extern "C" {
struct P {
    char p[0x10];
    int priority;
};

struct G {
    char p[0x49C];
    unsigned char equipRequested;
};
extern struct G g_MainMenu;
void LayoutSet_SetPriority(struct G *, int);
void MainMenu_DrawWidgets(struct G *);

int MainMenu_DrawCallback(int z, void *p)
{
    struct G *g;
    if (!((P *)p))
        return -1;
    g = &g_MainMenu;
    if (g->equipRequested == 1) {
        LayoutSet_SetPriority(g, ((P *)p)->priority);
        MainMenu_DrawWidgets(g);
    }
    return 0;
}
}
