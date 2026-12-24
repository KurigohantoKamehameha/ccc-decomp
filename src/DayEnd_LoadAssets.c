typedef unsigned char undefined;
typedef unsigned char undefined1;
typedef unsigned short undefined2;
typedef unsigned int undefined3;
typedef unsigned int undefined4;
typedef unsigned long long undefined8;
typedef unsigned char byte;
typedef unsigned char uchar;
typedef unsigned short ushort;
typedef unsigned int uint;
typedef unsigned long ulong;
typedef long long longlong;
typedef unsigned long long ulonglong;
typedef unsigned char bool;
typedef int code();
typedef unsigned int size_t;
typedef unsigned short word;
typedef unsigned int dword;
extern int D_089BBBC0;
extern int D_089BBBE0;
extern char D_089BBBF0[1];
extern char D_089BBC0C[1];
extern char D_089BBC2C[1];
extern int g_Sound;

int LayoutRes_Load();
int ResTable_Add();
int TexBank_Load();
int Sound_LoadBank();
int DayEnd_SetState();

extern int g_DayEndPos[2];

void DayEnd_LoadAssets(int param_1)

{
    int iVar1;

    if (*(int *)(param_1 + 0xc0) == 0) {
        g_DayEndPos[0] = 0;
        g_DayEndPos[1] = 0;
        iVar1 = LayoutRes_Load(D_089BBBF0, 0x43d, 1);
        if (((iVar1 == 0) || (iVar1 = ResTable_Add(D_089BBC0C, 0x43d), iVar1 == 0)) ||
            (iVar1 = TexBank_Load(D_089BBC2C, 0x271, 0), iVar1 == 0)) {
            DayEnd_SetState(param_1 + 0xb0, &D_089BBBE0, 0);
        } else {
            Sound_LoadBank(g_Sound, 7);
            DayEnd_SetState(param_1 + 0xb0, &D_089BBBC0, 0);
        }
    }
    return;
}
