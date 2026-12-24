struct Channel { unsigned char volume, expression, f3A, pan, f3C; char pad05[3]; unsigned group, bend; };
struct Sequence { char pad00[0x38]; struct Channel channels[16]; };
extern unsigned sceSsGetVoice(unsigned, unsigned);
extern int _sceSsSndp_calcAddPitch(unsigned, unsigned);
extern int func_0899B78C(int, int);

int func_0899D2F0(int status, int low, int high, struct Sequence *sequence)
{
    unsigned channel = status & 0xF;
    unsigned i, bend, voices;
    int fine = low & 0xFF;
    bend = (high & 0xFF) << 7;
    bend = fine | bend;
    if (bend > 0x3FFF)
        bend = 0x3FFF;
    sequence->channels[channel].bend = bend;
    voices = sceSsGetVoice(channel, sequence->channels[channel].group);
    if (voices != 0) {
        for (i = 0; i < 32; i++) {
            if ((voices >> i) & 1)
                func_0899B78C(i, _sceSsSndp_calcAddPitch(i, bend));
        }
    }
    return 0;
}
