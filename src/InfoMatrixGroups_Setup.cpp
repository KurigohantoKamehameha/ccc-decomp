extern "C" int Flag_Get(int);
struct G { int f0[6], f18[6], f30[6]; int f48; int p4C[16]; int f8C; int f90[96]; int f210; char p214[0x14]; signed char tbl[6][16];
    void Add(int k, int *b) { if (Flag_Get(f0[k]) && !Flag_Get(b[k])) { f18[k] = b[k]; f8C++; } f30[k] = b[k]; }
    void Copy(int k, int *n) { for (int i = 0; i < 16; i++) { int c = tbl[k][i]; if (c < 0) break; f90[(*n)++] = c; } }
};
extern "C" {
int InfoMatPop_IndexToId(int);
int InfoMatPop_GetLastFlag(int, int *);
}
extern "C" void InfoMatrixGroups_Setup(G *g, int *a, int *b, int id)
{
    g->f8C = 0;
    for (int i = 0; i < 6; i++)
        g->f0[i] = a[i];
    g->Add(0, b);
    g->Add(1, b);
    g->Add(2, b);
    g->Add(3, b);
    g->Add(4, b);
    g->Add(5, b);
    g->f210 = 0;
    g->f48 = -1;
    if (InfoMatPop_GetLastFlag(InfoMatPop_IndexToId(id), &g->f48) && !Flag_Get(g->f48)) {
        g->Copy(0, &g->f210);
        g->Copy(1, &g->f210);
        g->Copy(2, &g->f210);
        g->Copy(3, &g->f210);
        g->Copy(4, &g->f210);
        g->Copy(5, &g->f210);
    }
}
