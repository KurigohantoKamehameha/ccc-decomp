struct E { int a; int f4; };
struct P { struct E *e; struct E **p; };
extern int D_08A29774, D_08A29778, D_08A2977C; extern struct P *D_08B69ADC, *D_08B69AD8;
void GfxCmd_ResetLists(void){ int i, j; for (i = 0; i < D_08A29774; i++) { for (j = 0; j < D_08A29778; j++) { D_08B69ADC[i].e[j].f4 = 0; D_08B69ADC[i].p[j] = &D_08B69ADC[i].e[j]; D_08B69AD8[i].e[j].f4 = 0; D_08B69AD8[i].p[j] = &D_08B69AD8[i].e[j]; } } D_08A2977C = 0; }
