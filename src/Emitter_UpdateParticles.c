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
void Particle_Update(int param_1, int param_2);
int ParticleList_First(undefined2 *param_1);
int ParticleList_Next(undefined2 *param_1);
void ParticleList_RemoveCurrent(short *param_1);

void Emitter_UpdateParticles(int param_1)

{
    int iVar1;
    int iVar2;

    iVar2 = param_1 + 0xe0;
    iVar1 = ParticleList_First(iVar2);
    if (iVar1 != 0) {
        do {
            Particle_Update(iVar1, param_1);
            if ((*(char *)(iVar1 + 0x23c) & 2) != 0) {
                ParticleList_RemoveCurrent(iVar2);
            }
            iVar1 = ParticleList_Next(iVar2);
        } while (iVar1 != 0);
    }
    return;
}
