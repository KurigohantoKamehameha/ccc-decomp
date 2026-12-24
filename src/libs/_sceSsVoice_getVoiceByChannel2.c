struct Voice {
    unsigned char index;
    signed char state;
    char pad02[2];
    int height;
    char pad08[8];
    int f10;
    int f14;
    int sustain;
    char pad1C[0x38];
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

unsigned _sceSsVoice_getVoiceByChannel2(unsigned channel, int group)
{
    unsigned mask = 0, bit = 1, i, playing;
    if (D_08A2C494 == -1)
        return 0;
    if (channel >= 16)
        return 0;
    playing = ~sceSasGetEndFlag();
    for (i = 0; i < D_08AF4EC0; i++) {
        if (D_08AF4ED4[i].state == 3 || D_08AF4ED4[i].state == 7 || D_08AF4ED4[i].state == 5) {
            if (D_08AF4ED4[i].status == channel && D_08AF4ED4[i].f10 == group) {
                if (bit & D_08AF5BD4)
                    mask |= bit;
                else
                    mask |= bit & playing;
            }
        }
        bit <<= 1;
    }
    return mask;
}
