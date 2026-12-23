typedef struct Sound { char pad00[0xA4]; int banks[0xF1]; } Sound;
void Sound_StopBank(Sound *, int);
int Sound_UnloadBank(Sound *, int);
int Sound_FreeBank(Sound *s, int i)
{
    if (i < 0 || i >= 0xF1) return 0;
    if (s->banks[i] == -1) return 1;
    Sound_StopBank(s, i);
    int r = Sound_UnloadBank(s, s->banks[i]); if (r) s->banks[i] = -1; return r;
}
