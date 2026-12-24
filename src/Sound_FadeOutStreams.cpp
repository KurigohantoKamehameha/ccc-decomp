struct Chan { char pad00[0x24]; int voiceId; char pad28[0x18]; };
struct Fade { int mode; float value; float step; int pad; };
struct Sound { struct Chan ch[2]; int pad80; struct Fade fade[2]; };
#ifdef __cplusplus
extern "C" {
#endif
void Sound_StopAt3(int);
void Sound_FadeOutStreams(struct Sound *s, int frames) {
    int i;
    for (i = 0; i < 2; i++) {
        if (frames == 0) {
            Sound_StopAt3(i);
            s->ch[i].voiceId = -1;
        } else {
            s->fade[i].mode = 1;
            s->fade[i].value = 0.0f;
            s->fade[i].step = 1.0f / (float)frames;
        }
    }
}
#ifdef __cplusplus
}
#endif
