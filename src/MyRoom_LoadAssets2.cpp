#include "game/my_room.h"

extern "C" {
extern char D_089BD00C[1], D_089BD02C[1], D_089BD050[1], D_089BD070[1], D_089BD08C[1], D_089BCDB8[1], D_089BCD98[1];
extern void *g_Sound;

typedef struct Pos {
    int a;
    int b;
} Pos;

extern Pos g_MyRoomPos;

int MyRoom_LoadAssets(MyRoom *r);
int LayoutRes_Load(char *path, int id, int mode);
int ResTable_Add(char *path, int id);
int TexBank_Load(char *path, int id, int mode);
int LayoutRes_CenterScripts(int id);
void Sound_LoadBank(void *s, int id);
void MyRoom_SetState(void *msg, char *text, int a);
void MyRoom_SetPhase(void *msg, int a);
int FileRef_Load(char *path, int *a, int *b);
void FileRef_Set(void *p, int a, int b);

void MyRoom_LoadAssets2(MyRoom *myRoom)
{
    switch (myRoom->step) {
    case 0:
        g_MyRoomPos.a = 0;
        g_MyRoomPos.b = 0;
        if (MyRoom_LoadAssets(myRoom) == 0) {
            MyRoom_SetState(myRoom->state, D_089BCDB8, 0);
            return;
        }
        if (LayoutRes_Load(D_089BD00C, 0x442, 1) == 0 || LayoutRes_Load(D_089BD02C, 0x445, 1) == 0 ||
            ResTable_Add(D_089BD050, 0x442) == 0 || TexBank_Load(D_089BD070, 0x299, 0) == 0) {
            MyRoom_SetState(myRoom->state, D_089BCDB8, 0);
            break;
        }
        if (LayoutRes_CenterScripts(0x442) != 0 && LayoutRes_CenterScripts(0x445) != 0) {
            Sound_LoadBank(g_Sound, 4);
            Sound_LoadBank(g_Sound, 0x58);
            MyRoom_SetPhase(myRoom->state, 1);
            break;
        }
        MyRoom_SetState(myRoom->state, D_089BCDB8, 0);
        return;
    case 1:
        if (FileRef_Load(D_089BD08C, &g_MyRoomPos.a, &g_MyRoomPos.b) == 0) {
            MyRoom_SetState(myRoom->state, D_089BCDB8, 0);
            break;
        }
        FileRef_Set(myRoom->file, g_MyRoomPos.a, g_MyRoomPos.b);
        MyRoom_SetState(myRoom->state, D_089BCD98, 0);
        return;
    }
}
}
