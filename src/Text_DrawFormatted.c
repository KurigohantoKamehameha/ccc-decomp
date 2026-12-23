struct Vtx {
    float u, v;
    int color;
    float x, y, z;
};
struct TextObj {
    int f0;
    int f4;
    float f8;
    float fC;
    float f10;
    float f14;
    int f18;
    int f1C;
    int f20;
    int f24;
    int f28;
    int f2C;
    int f30;
    int f34;
    int f38;
    int f3C;
    int f40;
    int *f44;
    char *f48;
    struct Vtx *f4C;
    int f50;
    int f54;
};
int *GfxCmd_New(int);
int GfxCmd_Push(struct TextObj *, int, int);
struct Vtx *sceGuGetMemory(int);
int Text_Parse(const char *, int, int, int, int, int *, int *, int, int *, int *, int);
char *Text_Expand(const char *, char *, int);
int atoi(const char *);
int Text_DrawFormatted(float x, float y, int w, int h, int speed, int adv, int time, int f24, const char *str, int align, int color, float sx, float sy, int f18, unsigned int f1C, int a7, int s5, int s4, int s3) {
    int skip = 0;
    if (str) {
        struct TextObj *o = (struct TextObj *)GfxCmd_New(0x58);
        if (o) {
            int len;
            char buf[4];
            const char *p;
            GfxCmd_Push(o, a7, s5);
            o->f0 = 4;
            o->f8 = (float)(int)x;
            o->fC = (float)(int)y;
            o->f10 = sx;
            o->f14 = sy;
            o->f28 = align;
            o->f18 = f18;
            o->f1C = f1C;
            o->f24 = f24;
            o->f30 = speed;
            o->f34 = adv;
            o->f38 = time;
            o->f2C = color;
            o->f50 = s4;
            o->f54 = s3;
            if (w == -1) o->f3C = 0x10; else o->f3C = w;
            if (h == -1) o->f40 = 0x18; else o->f40 = h;
            o->f20 = Text_Parse(str, o->f3C, o->f40, f24, -1, 0, 0, 0, 0, &len, 10);
            o->f48 = Text_Expand(str, 0, len + 1);
            o->f4C = sceGuGetMemory(o->f20 * 0x60);
            o->f44 = (int *)GfxCmd_New(o->f20 * 4);
            p = o->f48;
            {
                int col = color;
                int n = o->f20;
                int i = 0;
                float ratio = (float)(unsigned int)((color >> 24) & 0xFF) / 255.0f;
                int cur = (color >> 24) & 0xFF;
                int count = 0;
                int span = speed;
                int wait = adv;
                int at = 0;
                for (i = 0; i < o->f20 * 4;) {
                    char c;
                    if (time != -1) {
                        cur = (time - at) * 255 / span;
                        o->f44[count] = at;
                        if (time >= at + span) cur = 255;
                        else if (cur < 0) break;
                    }
                    c = *p;
                    if (((unsigned char)c >= 0x81 && (unsigned char)c < 0xA0) || ((unsigned char)c >= 0xE0 && (unsigned char)c < 0xFD)) {
                        if (skip) { p += 2; continue; }
                        p += 2;
                    } else {
                        switch (c) {
                        case '#':
                            if (p[1] == 'C') {
                                if (p[2] == 'D' && p[3] == 'E' && p[4] == 'F') { col = color; p += 5; continue; }
                                if (!(o->f28 & 0x20)) {
                                    int r, g, b;
                                    buf[0] = p[2]; buf[1] = p[3]; buf[2] = p[4]; buf[3] = 0;
                                    r = atoi(buf) & 0xFF;
                                    buf[0] = p[5]; buf[1] = p[6]; buf[2] = p[7]; buf[3] = 0;
                                    g = atoi(buf) & 0xFF;
                                    buf[0] = p[8]; buf[1] = p[9]; buf[2] = p[10]; buf[3] = 0;
                                    b = atoi(buf) & 0xFF;
                                    if (color != (int)(((color >> 24) & 0xFF) << 24)) col = 0xFF000000 | b << 16 | g << 8 | r;
                                }
                                p += 11;
                                continue;
                            }
                            if (p[1] == 'R') {
                                if (p[2] == 'E' && p[3] == 'N' && p[4] == 'D') { p += 5; continue; }
                                if (p[2] == 'U' && p[3] == 'B') {
                                    if (p[4] == 'E') { skip = 0; p += 5; continue; }
                                    if (p[4] == 'S') { p += 5; skip = 1; continue; }
                                }
                                if (p[2] == 'O' && p[3] == 'F' && p[4] == 'S') { p += 9; continue; }
                                p += 11;
                                continue;
                            }
                            if (p[1] == 'S' && p[2] == 'P') {
                                p += 5;
                                if (skip) continue;
                                break;
                            }
                            if (p[1] == 'S') {
                                switch (p[2]) {
                                case '1': case '2': case '3': case '4': case '5': case '6': case '7':
                                    p += 3;
                                    continue;
                                }
                            } else if (p[1] == 'T') {
                                switch (p[2]) {
                                case '1': wait = (int)(adv * 5.0f); p += 3; continue;
                                case '2': wait = (int)(adv * 1.5f); p += 3; continue;
                                case '3': wait = (int)(adv * 1.25f); p += 3; continue;
                                case '4': wait = adv; p += 3; continue;
                                case '5': wait = (int)(adv * 0.75f); p += 3; continue;
                                case '6': wait = (int)(adv * 0.5f); p += 3; continue;
                                case '7': wait = (int)(adv * 0.25f); p += 3; continue;
                                }
                            }
                            p++;
                            if (skip) continue;
                            break;
                        case '\n': case '\r': case ' ':
                            if (p[1] == 0xD) p++;
                            p++;
                            continue;
                        default:
                            p++;
                            if (skip) continue;
                            break;
                        }
                    }
                    {
                        unsigned int k = ((int)(cur * ratio) & 0xFF) << 24 | (col >> 16 & 0xFF) << 16 | (col >> 8 & 0xFF) << 8 | (col & 0xFF);
                        o->f4C[i].color = k;
                        o->f4C[i + 1].color = k;
                        o->f4C[i + 2].color = k;
                        o->f4C[i + 3].color = k;
                    }
                    at += wait;
                    i += 4;
                    count++;
                }
                o->f20 = count;
            }
            return 1;
        }
    }
    return 0;
}
