extern "C" {
struct AvcCscInfo {
    int x, y, w, h;
    int pad[4];
};
struct Conv {
    int f0, f4, f8;
    void *buf;
    int f10, f14, f18, f1C, f20;
    int fmt;
    unsigned int f28;
    int scale;
    int f30, f34;
    void *mpeg;
};
struct Fade {
    bool on;
    int count;
};
extern const float D_08A1D348[];
extern Fade D_08B6C740;
extern char D_08ADFDC0[];
extern const short D_08A1D354[];
int MovieVideo_GetWindow(Conv *, int *, int *);
int sceMpegAvcCsc(void *, void *, AvcCscInfo *, int, void *);
void sceGuStart(int, void *, int);
void guState_08996E08(int);
void sceGuEnable(int);
void sceGuDisable(int, int);
void func_08997110(int, int, int, int);
void func_0899728C(int, int, int, int, void *);
void sceGuBlendFunc(int, int, int, int, int);
void func_08996FA8(int);
void func_08996C74(int, int, int, int);
void func_08996C90(int, int, int, int, int, int, int);
void func_08996680(void);
void func_08996750(int, int);
void func_0899699C(int);
void sceGuDrawArray(int, int, int, const void *, const void *);
}
template <class T> static inline T Clamp(const T &v, const T &lo, const T &hi) {
    T x = v, l = lo, h = hi, r = l;
    if (x >= l) {
        r = x;
        r = h < r ? h : r;
    }
    return r;
}
static inline int ClampFloatToInt(const float &v, const int &lo, const int &hi) {
    int h = hi, l = lo, x = (int)v, r = l;
    if (x >= l) {
        r = x;
        r = h < r ? h : r;
    }
    return r;
}
extern "C" int Movie_ConvertFrame(Conv *self, void *src) {
    float scale = D_08A1D348[self->scale];
    const float half = 0.5f;
    int ret;
    AvcCscInfo rect;
    int ox = (int)(240.0f - scale * 480.0f * half);
    void *buf = self->buf;
    float h = 272.0f * scale;
    int oy = (int)(136.0f - half * h);
    rect.x = 0;
    rect.y = 0;
    MovieVideo_GetWindow(self, &rect.w, &rect.h);
    ret = sceMpegAvcCsc(self->mpeg, src, &rect, 0x200, buf);
    if (ret != 0) {
        ret = -1;
    } else {
        sceGuStart(0, D_08ADFDC0, 0x10000);
        guState_08996E08(7);
        sceGuEnable(9);
        sceGuDisable(0x15, 0);
        switch (self->fmt) {
        case 0:
            func_08997110(0, 0, 0, 0);
            break;
        case 3:
            func_08997110(3, 0, 0, 0);
            break;
        case 1:
            func_08997110(1, 0, 0, 0);
            break;
        case 2:
            func_08997110(2, 0, 0, 0);
            break;
        }
        func_0899728C(0, 0x200, 0x200, 0x200, buf);
        sceGuBlendFunc(0, 10, 10, -1, 0);
        sceGuEnable(4);
        func_08996FA8(-1);
        int i = 0;
        do {
            func_08996C74(0x80, 0x110, (int)(scale * 128.0f), (int)h);
            func_08996C90((int)(ox + (i * 0x200 / 4) * scale), oy, 0, i * 0x200 / 4, 0, 0, 0);
            i++;
        } while (i < 4);
        sceGuDisable(0x15, 1);
        func_08996680();
        func_08996750(0, 0);
        if (D_08B6C740.on) {
            sceGuStart(0, D_08ADFDC0, 0x10000);
            sceGuBlendFunc(0, 2, 3, 0, 0);
            sceGuEnable(4);
            func_0899699C(9);
            func_08996FA8(ClampFloatToInt(Clamp(D_08B6C740.count / 5.0f, 0.0f, 1.0f) * 255.0f, 0, 255) << 24);
            sceGuDrawArray(6, 0x800100, 2, 0, D_08A1D354);
            sceGuEnable(9);
            func_08996680();
            func_08996750(0, 0);
            D_08B6C740.count++;
        }
    }
    return ret;
}
