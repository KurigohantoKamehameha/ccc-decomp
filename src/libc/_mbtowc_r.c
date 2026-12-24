struct Reent { int f[13]; const char *locale; };
extern const int D_08A2BE58[6][9], D_08A2BCA8[6][9];
extern const char D_08A26708[], D_08A26710[], D_08A26718[];
extern int strlen(const char *); extern int strcmp(const char *, const char *);
int _mbtowc_r(struct Reent *r, unsigned short *pwc, const char *s, unsigned n, int *state)
{
    unsigned short dummy; unsigned char *t = (unsigned char *)s;
    if (pwc == 0) pwc = &dummy;
    if (s != 0 && n == 0) return -1;
    if (r->locale == 0 || strlen(r->locale) <= 1) {
    } else if (!strcmp(r->locale, D_08A26708)) {
        int c1 = *t;
        if (s == 0) return 0;
        if ((c1 >= 0x81 && c1 <= 0x9f) || (c1 >= 0xe0 && c1 <= 0xef)) {
            int c2 = t[1];
            if (n <= 1) return -1;
            if ((c2 >= 0x40 && c2 <= 0x7e) || (c2 >= 0x80 && c2 <= 0xfc)) { *pwc = (c1 << 8) + c2; return 2; } else return -1;
        }
    } else if (!strcmp(r->locale, D_08A26710)) {
        int c1 = *t;
        if (s == 0) return 0;
        if (c1 >= 0xa1 && c1 <= 0xfe) {
            int c2 = t[1];
            if (n <= 1) return -1;
            if (c2 >= 0xa1 && c2 <= 0xfe) { *pwc = (c1 << 8) + c2; return 2; } else return -1;
        }
    } else if (!strcmp(r->locale, D_08A26718)) {
        int cur; int action, ch; unsigned char *p; unsigned i; int c;
        if (s == 0) { *state = 0; return 1; }
        cur = *state == 0 ? 0 : 3;
        p = t;
        for (i = 0; i < n; ++i) {
            c = t[i];
            switch (c) {
            case 0x1b: ch = 0; break;
            case '$': ch = 1; break;
            case '@': ch = 3; break;
            case '(': ch = 2; break;
            case 'B': ch = 4; break;
            case 'J': ch = 5; break;
            case 0: ch = 6; break;
            default: if (c >= 0x21 && c <= 0x7e) ch = 7; else ch = 8;
            }
            action = D_08A2BE58[cur][ch];
            cur = D_08A2BCA8[cur][ch];
            switch (action) {
            case 5: break;
            case 6: *state = 0; *pwc = 0; return i;
            case 0: *state = 0; *pwc = (unsigned short)*p; return i + 1;
            case 1: *state = 0; *pwc = ((unsigned short)p[0] << 8) + (unsigned short)p[1]; return i + 1;
            case 2: *state = 1; *pwc = ((unsigned short)p[0] << 8) + (unsigned short)p[1]; return (p - t) + 2;
            case 3: case 4: p = t + i + 1; break;
            case 7: default: return -1;
            }
        }
        return -1;
    }
    if (s == 0) return 0;
    *pwc = (unsigned short)*t;
    return *t != 0;
}
