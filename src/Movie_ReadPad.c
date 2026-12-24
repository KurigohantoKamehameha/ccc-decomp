typedef struct SceCtrlData {
    unsigned int TimeStamp;
    unsigned int Buttons;
    unsigned char Lx;
    unsigned char Ly;
    unsigned char Rsrv[6];
} SceCtrlData;
typedef struct MovieState {
    unsigned char skipping;
    char pad1[3];
    int fadeFrame;
} MovieState;
extern unsigned int D_08A2A168;
extern unsigned int D_08A2A16C;
extern MovieState g_MoviePlayback;
int sceCtrlReadBufferPositive(SceCtrlData *, int);
int Movie_ReadPad(void) {
    SceCtrlData pad;
    D_08A2A168 = D_08A2A16C;
    sceCtrlReadBufferPositive(&pad, 1);
    D_08A2A16C = pad.Buttons;
    if (g_MoviePlayback.skipping == 0) {
        if ((D_08A2A16C & ~D_08A2A168) & 8) {
            g_MoviePlayback.skipping = 1;
            g_MoviePlayback.fadeFrame = 0;
        }
    }
    return 0;
}
