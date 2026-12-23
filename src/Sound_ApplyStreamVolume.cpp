struct Chan { char pad00[0x1C]; int volume; char pad20[0x20]; };
struct Sound { struct Chan ch[2]; char pad80[0x19C60 - 0x80]; unsigned char v0; unsigned char v1; };
extern "C" {
int Sound_IsStreamPlaying(struct Sound *, int);
void At3_SetVolume(int, int);
}
inline unsigned char BaseVolume(struct Sound *s, int ch) { return ch == 0 ? s->v0 : s->v1; }
extern "C" void Sound_ApplyStreamVolume(struct Sound *s, int ch, int vol) {
    if (Sound_IsStreamPlaying(s, ch)) {
        At3_SetVolume(ch, (int)((float)vol * ((float)BaseVolume(s, ch) / 10.0f)));
        s->ch[ch].volume = (int)((float)vol * 0.25f);
    }
}
