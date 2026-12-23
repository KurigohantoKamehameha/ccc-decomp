extern "C" {
struct S { char p[0x50]; char l0[0x60], l1[0x60]; char seq[0x10]; int f120; int f124, f128, f12C; void *f130[7]; int f14C; };
struct Ent { int id, frame, c; };
extern void *D_08B655B0; extern int D_089BAB38[3], D_089BAB44[3]; extern Ent D_089BAB5C[7];
extern char D_089BABC0[1], D_089BABE4[1], D_089BAC0C[1], D_089BAC30[1], D_089BAC58[1], D_089BAC80[1], D_089BACA8[1], D_089BAB10[1], D_089BAB20[1];
int LayoutRes_Load(void *, int, int); int TexBank_Load(void *, int, int); int ResTable_Add(void *, int); void *File_Load(void *, int, int, int, int, int);
void StaffRoll_SetState(void *, void *, int); void StaffRoll_SetPhase(void *, int); void func_089565E8(void *, int, int); int func_089564A4(void); void func_0895644C(void);
void Layout_Setup(void *, int, int, int, int, int); void Layout_PlayMotion(void *, int, int, int); void *func_089566C4(int, int); int ScreenFx_StartFade(int, int, int, int); int ScreenFx_StartFieldFade(int, int, int);
void StaffRoll_LoadAssets(S *s)
{
    switch (s->f120) {
    case 0:
        D_08B655B0 = 0;
        if (!LayoutRes_Load(D_089BABC0, 0x446, 1) || !LayoutRes_Load(D_089BABE4, 0x449, 1)) {
            StaffRoll_SetState(s->seq, D_089BAB10, 0);
            return;
        }
        if (!ResTable_Add(D_089BAC0C, 0x445)) {
            StaffRoll_SetState(s->seq, D_089BAB10, 0);
            return;
        }
        if (!TexBank_Load(D_089BAC30, 0x196, 0) || !TexBank_Load(D_089BAC58, 0x197, 0) || !TexBank_Load(D_089BAC80, 0x198, 0)) {
            StaffRoll_SetState(s->seq, D_089BAB10, 0);
            return;
        }
        D_08B655B0 = File_Load(D_089BACA8, 0, 0, -1, 0, 0);
        if (D_08B655B0)
            func_089565E8(D_08B655B0, 1, 0);
        if (!func_089564A4())
            func_0895644C();
        StaffRoll_SetPhase(s->seq, 1);
        break;
    case 1:
        char *l = s->l0;
        Layout_Setup(l, 0x446, 0x445, 0x196, 1, 1);
        Layout_PlayMotion(l, s->f128[D_089BAB38], 1, 0);
        char *m = s->l1;
        Layout_Setup(m, 0x449, 0x445, 0x196, 1, 1);
        Layout_PlayMotion(m, s->f128[D_089BAB44], 1, 0);
        for (unsigned int i = 0; i < 7; i++) {
            if (s->f12C == D_089BAB5C[i].frame && !s->f14C[s->f130]) {
                s->f14C[s->f130] = func_089566C4(D_089BAB5C[i].id, 1);
                s->f14C++;
            }
        }
        ScreenFx_StartFade(0, 0, 0, 0);
        ScreenFx_StartFieldFade(0, 0, 0);
        StaffRoll_SetState(s->seq, D_089BAB20, 0);
        break;
    }
}
}
