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
typedef unsigned short word;
typedef unsigned int dword;
extern int g_VolatileMemBase;
extern int g_VolatileMemSize;
int sceKernelVolatileMemLock();

undefined4 VolatileMem_Lock(undefined4 *param_1, undefined4 *param_2)

{
    int iVar1;

    iVar1 = sceKernelVolatileMemLock(0, &g_VolatileMemBase, &g_VolatileMemSize);
    if (iVar1 < 0) {
        g_VolatileMemBase = 0;
        *param_1 = 0;
        g_VolatileMemSize = 0;
        *param_2 = 0;
        return 0;
    }
    *param_1 = g_VolatileMemBase;
    *param_2 = g_VolatileMemSize;
    return 1;
}
