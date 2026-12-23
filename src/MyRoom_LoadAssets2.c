extern char D_089BD00C[1], D_089BD02C[1], D_089BD050[1], D_089BD070[1], D_089BD08C[1], D_089BCDB8[1], D_089BCD98[1];
extern void *g_Sound;
typedef struct Pos { int a; int b; } Pos;
extern Pos D_08B65658;
typedef struct Room { char pad0[0x110]; char msg[0x10]; int step; char pad124[0x1A0 - 0x124]; char f1A0[4]; } Room;
int MyRoom_LoadAssets(Room *r);
int LayoutRes_Load(char *path, int id, int mode);
int ResTable_Add(char *path, int id);
int TexBank_Load(char *path, int id, int mode);
int func_088B988C(int id);
void Sound_LoadBank(void *s, int id);
void MyRoom_SetState(void *msg, char *text, int a);
void MyRoom_SetPhase(void *msg, int a);
int FileRef_Load(char *path, int *a, int *b);
void FileRef_Set(void *p, int a, int b);
void MyRoom_LoadAssets2(Room *r)
{
    switch (r->step) {
    case 0:
        D_08B65658.a = 0;
        D_08B65658.b = 0;
        if (MyRoom_LoadAssets(r) == 0) {
            MyRoom_SetState(r->msg, D_089BCDB8, 0);
            return;
        }
        if (LayoutRes_Load(D_089BD00C, 0x442, 1) == 0 || LayoutRes_Load(D_089BD02C, 0x445, 1) == 0 ||
            ResTable_Add(D_089BD050, 0x442) == 0 || TexBank_Load(D_089BD070, 0x299, 0) == 0) {
            MyRoom_SetState(r->msg, D_089BCDB8, 0);
            break;
        }
        if (func_088B988C(0x442) != 0 && func_088B988C(0x445) != 0) {
            Sound_LoadBank(g_Sound, 4);
            Sound_LoadBank(g_Sound, 0x58);
            MyRoom_SetPhase(r->msg, 1);
            break;
        }
        MyRoom_SetState(r->msg, D_089BCDB8, 0);
        return;
    case 1:
        if (FileRef_Load(D_089BD08C, &D_08B65658.a, &D_08B65658.b) == 0) {
            MyRoom_SetState(r->msg, D_089BCDB8, 0);
            break;
        }
        FileRef_Set(r->f1A0, D_08B65658.a, D_08B65658.b);
        MyRoom_SetState(r->msg, D_089BCD98, 0);
        return;
    }
}
