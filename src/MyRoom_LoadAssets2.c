extern char D_089BD00C[1], D_089BD02C[1], D_089BD050[1], D_089BD070[1], D_089BD08C[1], D_089BCDB8[1], D_089BCD98[1];
extern void *g_Sound;
typedef struct Pos { int a; int b; } Pos;
extern Pos D_08B65658;
typedef struct Room { char pad0[0x110]; char msg[0x10]; int step; char pad124[0x1A0 - 0x124]; char f1A0[4]; } Room;
int MyRoom_LoadAssets(Room *r);
int LayoutRes_Load(char *path, int id, int mode);
int func_088E5674(char *path, int id);
int TexBank_Load(char *path, int id, int mode);
int func_088B988C(int id);
void Sound_LoadBank(void *s, int id);
void func_089A48C0(void *msg, char *text, int a);
void func_089A4900(void *msg, int a);
int func_088054F8(char *path, int *a, int *b);
void func_0880562C(void *p, int a, int b);
void MyRoom_LoadAssets2(Room *r)
{
    switch (r->step) {
    case 0:
        D_08B65658.a = 0;
        D_08B65658.b = 0;
        if (MyRoom_LoadAssets(r) == 0) {
            func_089A48C0(r->msg, D_089BCDB8, 0);
            return;
        }
        if (LayoutRes_Load(D_089BD00C, 0x442, 1) == 0 || LayoutRes_Load(D_089BD02C, 0x445, 1) == 0 ||
            func_088E5674(D_089BD050, 0x442) == 0 || TexBank_Load(D_089BD070, 0x299, 0) == 0) {
            func_089A48C0(r->msg, D_089BCDB8, 0);
            break;
        }
        if (func_088B988C(0x442) != 0 && func_088B988C(0x445) != 0) {
            Sound_LoadBank(g_Sound, 4);
            Sound_LoadBank(g_Sound, 0x58);
            func_089A4900(r->msg, 1);
            break;
        }
        func_089A48C0(r->msg, D_089BCDB8, 0);
        return;
    case 1:
        if (func_088054F8(D_089BD08C, &D_08B65658.a, &D_08B65658.b) == 0) {
            func_089A48C0(r->msg, D_089BCDB8, 0);
            break;
        }
        func_0880562C(r->f1A0, D_08B65658.a, D_08B65658.b);
        func_089A48C0(r->msg, D_089BCD98, 0);
        return;
    }
}
