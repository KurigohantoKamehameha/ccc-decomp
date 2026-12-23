struct Chan { char pad00[0x1C]; int volume; char pad20[0x20]; };
struct Sound { struct Chan ch[2]; char pad80[0x19C60 - 0x80]; unsigned char v0; unsigned char v1; };
extern "C" {
int func_08912D28(struct Sound *, int);
void func_0891052C(int, int);
}
inline unsigned char BaseVolume(struct Sound *s, int ch) { return ch == 0 ? s->v0 : s->v1; }
extern "C" void func_08912D88(struct Sound *s, int ch, int vol) {
    if (func_08912D28(s, ch)) {
        func_0891052C(ch, (int)((float)vol * ((float)BaseVolume(s, ch) / 10.0f)));
        s->ch[ch].volume = (int)((float)vol * 0.25f);
    }
}
