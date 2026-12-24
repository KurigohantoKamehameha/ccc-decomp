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
int RenderTask_Draw();

void RenderTask_DrawAll(int param_1)

{
    uint *puVar1;
    int iVar2;
    int iVar3;

    iVar3 = 0;
    if (iVar3 < *(int *)(param_1 + 0x84)) {
        iVar2 = 0;
        do {
            puVar1 = (uint *)(*(int *)(param_1 + 0x88) + iVar2);
            if ((*puVar1 & 1) != 0) {
                RenderTask_Draw(param_1, puVar1);
            }
            iVar3 = iVar3 + 1;
            iVar2 = iVar2 + 0x1e0;
        } while (iVar3 < *(int *)(param_1 + 0x84));
    }
    return;
}
