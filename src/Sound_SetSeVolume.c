typedef struct Sound { char pad0[0x19C61]; unsigned char level; } Sound;
void SeVoice_SetVolume(void *, int);
void Sound_SetSeVolume(Sound *s, void *ch, int vol)
{
    if (ch) {
        int v = (int)(vol * (s->level / 10.0f));
        int neg = v < 0;
        int r = 0;
        if (!neg) {
            r = v;
            if ((0x7F < r) != 0) r = 0x7F;
        }
        SeVoice_SetVolume(ch, r);
    }
}
