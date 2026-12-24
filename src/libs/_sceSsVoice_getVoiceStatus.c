struct Voice {
    char f00;
    signed char state;
    char pad02[2];
    int height;
    char pad08[8];
    int f10;
    char pad14[0x40];
    int group;
    char pad58[4];
    unsigned char status, note;
    char pad5E[10];
};

extern int D_08A2C494;
extern unsigned D_08AF4EC0;
extern struct Voice D_08AF4ED4[];
extern unsigned D_08AF5BD4;
extern unsigned sceSasGetEndFlag(void);

int _sceSsVoice_getVoiceStatus(unsigned voice)
{
    int state;
    if (D_08A2C494 == -1)
        return 0x80450001;
    if (voice >= D_08AF4EC0)
        return 0x80450011;
    state = D_08AF4ED4[voice].state;
    if (state == 0)
        return 0;
    if (sceSasGetEndFlag() & ~D_08AF5BD4 & (1 << voice))
        return 1;
    return state;
}
