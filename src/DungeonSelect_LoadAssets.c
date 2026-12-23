extern char D_089BC8DC[1], D_089BC904[1], D_089BC92C[1], D_089BC954[1], D_089BC980[1], D_089BC788[1], D_089BC760[1];
extern void *g_Sound;
typedef struct Sel { char pad0[0x110]; char msg[0x10]; int step; char pad124[0x300 - 0x124]; void *data; void *entries; int count; } Sel;
int LayoutRes_Load(char *path, int id, int mode);
int ResTable_Add(char *path, int id);
int TexBank_Load(char *path, int id, int mode);
int func_088B988C(int id);
void Sound_LoadBank(void *s, int id);
void DungeonSelect_SetState(void *msg, char *text, int a);
void DungeonSelect_SetPhase(void *msg, int a);
void *File_Load(char *path, int a, unsigned int *size, int b, int c, int d);
void DungeonSelect_LoadAssets(Sel *s)
{
    switch (s->step) {
    case 0:
        if (LayoutRes_Load(D_089BC8DC, 0x42E, 1) == 0 || LayoutRes_Load(D_089BC904, 0x42F, 1) == 0 ||
            ResTable_Add(D_089BC92C, 0x42E) == 0 || TexBank_Load(D_089BC954, 0x26C, 0) == 0) {
            DungeonSelect_SetState(s->msg, D_089BC788, 0);
            break;
        }
        if (func_088B988C(0x42E) != 0 && func_088B988C(0x42F) != 0) {
            Sound_LoadBank(g_Sound, 0xA);
            DungeonSelect_SetPhase(s->msg, 1);
            break;
        }
        DungeonSelect_SetState(s->msg, D_089BC788, 0);
        return;
    case 1: {
        unsigned int size = 0;
        void *p;
        p = s->data = File_Load(D_089BC980, 0, &size, -1, 0, 0);
        if (p != 0) {
            s->entries = p;
            s->count = size / 0x90;
            DungeonSelect_SetState(s->msg, D_089BC760, 0);
        } else {
            DungeonSelect_SetState(s->msg, D_089BC788, 0);
        }
        break;
    }
    }
}
