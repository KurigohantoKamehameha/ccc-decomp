#include "game/vec.h"

struct Chan { const char *name; int f4; int f8; int ch; int f10; int f14; int volume; unsigned char kind; int id; int f24; int times[2]; int index; int f34[3]; };
struct Fade { int mode; float value; float step; int target; };
struct Sound { int f0; struct Chan ch[2]; struct Fade fade[2]; char padA4[0x468 - 0xA4]; int ids[0x32F6]; int times[0x32F6]; char pad19C18[8]; struct Mat44A view; unsigned char v0; unsigned char v1; };
extern "C" {
extern struct Mat44A g_IdentityMatrix;
extern unsigned char g_SoundChannelStarted[1];
extern int g_NextVoiceIds[1];
extern struct Chan g_NextStreams[1];
extern struct Fade g_NextFades[1];
extern char *g_Camera;
struct Mat44A *Camera_GetListenerMatrix(void *);
int At3_IsPlaying(int);
int Sound_GetStopTimeAt3(int);
int At3_IsFinished(int);
void At3_UpdateDelay(int);
void At3_SetVolume(int, int);
void Sound_StopAt3(int);
int Sound_PlayAt3(struct Chan *);
void Sound_UpdateQueuedSe(struct Sound *);
void SeVoice_UpdateFinished(void);
}
inline unsigned char BaseVolume(struct Sound *s, int ch) { return ch == 0 ? s->v0 : s->v1; }
inline void SetVolume(struct Sound *s, int ch, int vol) { At3_SetVolume(ch, (int)((float)vol * ((float)BaseVolume(s, ch) / 10.0f))); }
inline int Lerp(const int &a, const int &b, const float &t) { return (int)((float)a + (float)(b - a) * t); }
extern "C" void Sound_Update(struct Sound *s) {
    struct Mat44A view = g_IdentityMatrix;
    if (g_Camera) view = *Camera_GetListenerMatrix(g_Camera + 0x50);
    s->view = view;
    int n = 0;
    for (int i = 0; i < 0x32F6; i++) {
        int ch = s->ids[i];
        if (ch != -1) {
            if (!At3_IsPlaying(ch)) {
                s->times[i] = Sound_GetStopTimeAt3(s->ids[i]);
                s->ids[i] = -1;
            } else {
                if (s->fade[ch].mode == 0) {
                    if (At3_IsFinished(ch)) {
                        int vol = Lerp(0, s->ch[ch].volume, s->fade[ch].value);
                        SetVolume(s, ch, vol);
                        s->fade[ch].value += s->fade[ch].step;
                        if (vol >= s->ch[ch].volume) s->fade[ch].mode = 2;
                    }
                } else if (s->fade[ch].mode == 1) {
                    int vol = Lerp(s->ch[ch].volume, 0, s->fade[ch].value);
                    SetVolume(s, ch, vol);
                    s->fade[ch].value += s->fade[ch].step;
                    if (vol <= 0) {
                        s->fade[ch].mode = 2;
                        Sound_StopAt3(ch);
                        s->ch[ch].id = -1;
                    }
                } else if (s->fade[ch].mode == 3) {
                    int vol = Lerp(s->ch[ch].volume, s->fade[ch].target, s->fade[ch].value);
                    SetVolume(s, ch, vol);
                    s->fade[ch].value += s->fade[ch].step;
                    if (s->fade[ch].value > 1.0f) {
                        s->fade[ch].mode = 2;
                        vol = s->ch[ch].volume = s->fade[ch].target;
                        SetVolume(s, ch, vol);
                    }
                } else {
                    SetVolume(s, ch, s->ch[ch].volume);
                }
            }
            At3_UpdateDelay(ch);
            n++;
        }
        if (n >= 2) break;
    }
    for (int i = 0; i < 2; i++) {
        if (g_SoundChannelStarted[i] && !At3_IsPlaying(i)) {
            s->ch[i] = g_NextStreams[i];
            s->fade[i] = g_NextFades[i];
            g_SoundChannelStarted[i] = 0;
            if (Sound_PlayAt3(&s->ch[i]) >= 0) {
                if (s->fade[i].mode == 0) At3_SetVolume(i, 0);
                s->ids[g_NextVoiceIds[i]] = i;
            }
        }
    }
    Sound_UpdateQueuedSe(s);
    SeVoice_UpdateFinished();
}
