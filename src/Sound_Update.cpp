struct __attribute__((aligned(16))) Mat4 { float m[4][4]; };
struct Chan { const char *name; int f4; int f8; int ch; int f10; int f14; int volume; unsigned char kind; int id; int f24; int times[2]; int index; int f34[3]; };
struct Fade { int mode; float value; float step; int target; };
struct Sound { int f0; struct Chan ch[2]; struct Fade fade[2]; char padA4[0x468 - 0xA4]; int ids[0x32F6]; int times[0x32F6]; char pad19C18[8]; struct Mat4 view; unsigned char v0; unsigned char v1; };
extern "C" {
extern struct Mat4 D_08B64E10;
extern unsigned char D_08ADFB90[1];
extern int D_08ADFB94[1];
extern struct Chan D_08ADFB9C[1];
extern struct Fade D_08ADFC1C[1];
extern char *D_08A27468;
struct Mat4 *func_088F2F2C(void *);
int func_08910440(int);
int Sound_GetStopTimeAt3(int);
int func_08910A00(int);
void func_08910A14(int);
void func_0891052C(int, int);
void Sound_StopAt3(int);
int Sound_PlayAt3(struct Chan *);
void func_08913574(struct Sound *);
void func_08911638(void);
}
inline unsigned char BaseVolume(struct Sound *s, int ch) { return ch == 0 ? s->v0 : s->v1; }
inline void SetVolume(struct Sound *s, int ch, int vol) { func_0891052C(ch, (int)((float)vol * ((float)BaseVolume(s, ch) / 10.0f))); }
inline int Lerp(const int &a, const int &b, const float &t) { return (int)((float)a + (float)(b - a) * t); }
extern "C" void Sound_Update(struct Sound *s) {
    struct Mat4 view = D_08B64E10;
    if (D_08A27468) view = *func_088F2F2C(D_08A27468 + 0x50);
    s->view = view;
    int n = 0;
    for (int i = 0; i < 0x32F6; i++) {
        int ch = s->ids[i];
        if (ch != -1) {
            if (!func_08910440(ch)) {
                s->times[i] = Sound_GetStopTimeAt3(s->ids[i]);
                s->ids[i] = -1;
            } else {
                if (s->fade[ch].mode == 0) {
                    if (func_08910A00(ch)) {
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
            func_08910A14(ch);
            n++;
        }
        if (n >= 2) break;
    }
    for (int i = 0; i < 2; i++) {
        if (D_08ADFB90[i] && !func_08910440(i)) {
            s->ch[i] = D_08ADFB9C[i];
            s->fade[i] = D_08ADFC1C[i];
            D_08ADFB90[i] = 0;
            if (Sound_PlayAt3(&s->ch[i]) >= 0) {
                if (s->fade[i].mode == 0) func_0891052C(i, 0);
                s->ids[D_08ADFB94[i]] = i;
            }
        }
    }
    func_08913574(s);
    func_08911638();
}
