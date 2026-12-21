typedef struct { char p[0x180]; char layout[0x60]; } Screen;
extern const char D_089B173C[1], D_089B175C[1];
extern int D_08A285FC[36], D_08A2D6A4[36];
extern void TexBank_Load(const char *, int, int);
extern void LayoutRes_Load(const char *, int, int);
extern void Layout_Setup(void *, int, int, int, int, int);
extern int func_088B8908(void *, int);
extern void Layout_ShowPartNamed(void *, int, unsigned char);
extern void Layout_SetPart(void *, int, int);
extern void Layout_ShowPart(void *, int, int);
extern void Layout_PlayMotion(void *, int, int, int);
extern void Layout_Update(void *);
void func_0885863C(Screen *s)
{
    TexBank_Load(D_089B173C, 0x1F5, 0);
    LayoutRes_Load(D_089B175C, 0x7D4, 1);
    Layout_Setup(s->layout, 0x7D4, 0x7D0, 0x1F5, 1, 1);
    int i;
    for (i = 0; i < 36; i++) D_08A2D6A4[i] = func_088B8908(s->layout, D_08A285FC[i]);
    Layout_ShowPartNamed(s->layout, D_08A285FC[18], 0);
    Layout_SetPart(s->layout, 0, 0x134000B);
    Layout_SetPart(s->layout, 0x3C, 0x1340042);
    Layout_SetPart(s->layout, 0x3D, 0x1340042);
    Layout_ShowPart(s->layout, 0x39, 0);
    Layout_PlayMotion(s->layout, 0xE, 1, 0);
    Layout_Update(s->layout);
}
