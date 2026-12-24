extern "C" {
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
typedef int code(...);
typedef unsigned int size_t;
typedef unsigned short word;
typedef unsigned int dword;
int EmitterPool_Get(...);

int EmitterPool_GetParent(short param_1)

{
    int iVar1;

    iVar1 = EmitterPool_Get((int)param_1);
    if (iVar1 == 0) {
        return 0;
    }
    iVar1 = EmitterPool_Get((int)*(short *)(iVar1 + 0xda));
    return iVar1;
}
}
