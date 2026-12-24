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

unsigned _sceSsVoice_getVoiceByGroup(int group)
{
    unsigned mask, bit, i;
    if (D_08A2C494 == -1)
        return 0;
    if (group < 1 || group > 0x7F)
        return 0;
    mask = 0;
    bit = 1;
    for (i = 0; i < D_08AF4EC0; i++) {
        if (D_08AF4ED4[i].state == 3 || D_08AF4ED4[i].state == 7) {
            if (D_08AF4ED4[i].group == group)
                mask |= bit;
        }
        bit <<= 1;
    }
    return mask;
}
