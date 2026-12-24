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
int SoundSystem_UnloadModules();
int At3_Shutdown();
int SeVoice_Shutdown();
int sceWaveExit();

int SoundSystem_Shutdown(void)

{
    int iVar1;

    iVar1 = At3_Shutdown();
    if (iVar1 < 0) {
        return -1;
    }
    iVar1 = SeVoice_Shutdown();
    if (iVar1 < 0) {
        return -1;
    }
    iVar1 = sceWaveExit();
    if (iVar1 < 0) {
        return -1;
    }
    iVar1 = SoundSystem_UnloadModules();
    if (iVar1 < 0) {
        return -1;
    }
    return iVar1;
}
