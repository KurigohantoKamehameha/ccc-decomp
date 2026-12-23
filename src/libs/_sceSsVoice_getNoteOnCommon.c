struct Note {
    char pad00[12];
    signed char f0C;
    unsigned char f0D;
    signed char f0E;
    unsigned char f0F, f10;
    char pad11[12];
    unsigned char f1D;
    char pad1E[10];
};

struct Voice {
    char pad00[0x2C];
    int f2C;
    char pad30[0x10];
    struct Note note;
};

extern struct Voice D_08AF4ED4[];

void _sceSsVoice_getNoteOnCommon(int index, int *out50, int *out4F, int *out5D, int *out4C,
                                  int *out4D, int *out4E, int *out2C)
{
    struct Voice *voice = &D_08AF4ED4[index];
    struct Note *note = &voice->note;
    *out50 = note->f10;
    *out4F = note->f0F;
    *out5D = voice->note.f1D;
    *out4C = note->f0C;
    *out4D = note->f0D;
    *out4E = note->f0E;
    *out2C = voice->f2C;
}
