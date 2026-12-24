typedef char *va_list;
struct __sbuf { unsigned char *_base; int _size; };
typedef struct __sFILE {
    unsigned char *_p; int _r; int _w; short _flags; short _file; struct __sbuf _bf; int _lbfsize; void *_cookie;
    int (*_read)(void *, char *, int); int (*_write)(void *, const char *, int); int (*_seek)(void *, int, int); int (*_close)(void *);
    struct __sbuf _ub; unsigned char *_up; int _ur; unsigned char _ubuf[3]; unsigned char _nbuf[1]; struct __sbuf _lb; int _blksize; int _offset; struct _reent *_data;
} FILE;
typedef unsigned short wchar_t_;
extern struct _reent *D_08A2BCA4;
extern int D_08A2C488;
extern const char D_08A26778[16], D_08A26788[16];
int _mbtowc_r(struct _reent *, wchar_t_ *, const char *, unsigned, int *);
void *memcpy(void *, const void *, unsigned);
void *memchr(const void *, int, unsigned);
unsigned strlen(const char *);
unsigned _vfwrite(int, const char *, unsigned, int);
int localeconv(void);
double func_0899302C(double);
char *fftoa(double, int, char, int, char *);
char *add_separators(char *, char *, char *, int *);
#define put(fp, s, n) { \
    if (fp->_flags & 0x200) { \
        if (fp->_w > (n)) { memcpy(fp->_p, s, n); fp->_p += (n); fp->_w -= (n); } \
        else { memcpy(fp->_p, s, fp->_w); fp->_p += fp->_w; fp->_w = 0; } \
    } else { \
        if (fp->_file == 0 && fp->_flags == 0) fp->_file = 1; \
        _vfwrite(fp->_file, s, n, 0); \
    } }
#define PAD(howmany, with) { n = (howmany); if (n > 0) { while (n > 16) { put(fp, with, 16); n -= 16; } put(fp, with, n); } }
#define ARG(t) (*(t *)((ap += 4) - 4))
#define QARG(t) (ap = ap + ((int)ap & 7) + 8, *(t *)(ap - 8))
#define SARG() (flags & 0x20 ? QARG(long long) : flags & 0x10 ? ARG(long) : flags & 0x40 ? (long)(short)ARG(int) : (long)ARG(int))
#define UARG() (flags & 0x20 ? QARG(unsigned long long) : flags & 0x10 ? ARG(unsigned long) : flags & 0x40 ? (unsigned long)(unsigned short)ARG(int) : (unsigned long)ARG(unsigned))
int _vfprintf_r(struct _reent *data, FILE *fp, const char *fmt0, va_list ap)
{
    const char *fmt; int ch; int n, m; char *cp; int flags, ret, width, prec; char sign; wchar_t_ wc; unsigned long long uq; int base, dprec, realsz; int size; char *xdigs; char buf[348]; char ox[2]; int state; double fpvalue; int lc = localeconv();
    state = 0; fmt = fmt0; ret = 0;
    for (;;) {
        cp = (char *)fmt;
        while ((n = _mbtowc_r(D_08A2BCA4, &wc, fmt, D_08A2C488, &state)) > 0) {
            fmt += n;
            if (wc == '%') { fmt--; break; }
        }
        if ((m = fmt - cp) != 0) { put(fp, cp, m) ret += m; }
        if (n <= 0) goto done;
        if (fp->_w <= 0 && (fp->_flags & 0x200)) goto done;
        fmt++;
        flags = 0; dprec = 0; width = 0; prec = -1; sign = 0;
rflag:  ch = *fmt++;
reswitch: switch (ch) {
        case ' ': if (!sign) sign = ' '; goto rflag;
        case '#': flags |= 1; goto rflag;
        case '\'': flags |= 0x200; goto rflag;
        case '*': if ((width = ARG(int)) >= 0) goto rflag; width = -width;
        case '-': flags |= 4; goto rflag;
        case '+': sign = '+'; goto rflag;
        case '.':
            if ((ch = *fmt++) == '*') { n = ARG(int); prec = n < 0 ? -1 : n; goto rflag; }
            n = 0;
            while ((unsigned)(ch - '0') <= 9) { n = 10 * n + (ch - '0'); ch = *fmt++; }
            prec = n < 0 ? -1 : n;
            goto reswitch;
        case '0': flags |= 0x80; goto rflag;
        case '1': case '2': case '3': case '4': case '5': case '6': case '7': case '8': case '9':
            n = 0;
            do { n = 10 * n + (ch - '0'); ch = *fmt++; } while ((unsigned)(ch - '0') <= 9);
            width = n;
            goto reswitch;
        
        case 'L': flags |= 8; goto rflag;
        case 'h': flags |= 0x40; goto rflag;
        case 'l': if (*fmt == 'l') { fmt++; flags |= 0x20; } else flags |= 0x10; goto rflag;
        case 'q': flags |= 0x20; goto rflag;
        case 'c': *(cp = buf) = ARG(int); size = 1; sign = 0; break;
        case 'D': flags |= 0x10;
        case 'd': case 'i':
            uq = SARG();
            if ((long long)uq < 0) { uq = -uq; sign = '-'; }
            base = 1;
            goto number;
        
        case 'e': case 'E': case 'f': case 'g': case 'G': {
            int strip = 0, alt = flags & 1;
            if (prec == -1) prec = 6;
            fpvalue = QARG(double);
            if (ch == 'g' || ch == 'G') {
                double x; int form;
                if (fpvalue != 0.0) x = func_0899302C(fpvalue < 0.0 ? -fpvalue : fpvalue); else x = 1.0;
                form = 'f';
                if (x < -4.0 || x >= prec) form = ch == 'g' ? 'e' : 'E';
                ch = form;
                strip = 1;
            }
            if (alt) { if (prec == 0) prec = 1; strip = 0; }
            cp = fftoa(fpvalue, prec, ch, strip, &sign);
            size = strlen(cp);
            if (flags & 0x200) cp = add_separators(cp, cp, cp + size, &size);
            break;
        }
        case 'n':
            if (flags & 0x20) *ARG(long long *) = ret;
            else if (flags & 0x10) *ARG(long *) = ret;
            else if (flags & 0x40) *ARG(short *) = ret;
            else *ARG(int *) = ret;
            continue;
        case 'O': flags |= 0x10;
        case 'o': uq = UARG(); base = 0; goto nosign;
        case 'p': uq = (unsigned)ARG(void *); base = 2; xdigs = "0123456789abcdef"; flags |= 2; ch = 'x'; goto nosign;
        case 's':
            if ((cp = ARG(char *)) == 0) cp = "(null)";
            if (prec >= 0) {
                char *p = memchr(cp, 0, prec);
                if (p != 0) { size = p - cp; if (size > prec) size = prec; } else size = prec;
            } else size = strlen(cp);
            sign = 0;
            break;
        case 'U': flags |= 0x10;
        case 'u': uq = UARG(); base = 1; goto nosign;
        case 'X': xdigs = "0123456789ABCDEF"; goto hex;
        case 'x': xdigs = "0123456789abcdef";
hex:        uq = UARG(); base = 2;
            if (flags & 1 && uq != 0) flags |= 2;
nosign:     sign = 0;
number:     if ((dprec = prec) >= 0) flags &= ~0x80;
            cp = buf + 348;
            if (uq != 0 || prec != 0) {
                switch (base) {
                case 0:
                    do { *--cp = (uq & 7) + '0'; uq >>= 3; } while (uq);
                    if (flags & 1 && *cp != '0') *--cp = '0';
                    break;
                case 1:
                    while (uq >= 10) { *--cp = (uq % 10) + '0'; uq /= 10; }
                    *--cp = uq + '0';
                    break;
                case 2:
                    do { *--cp = xdigs[uq & 15]; uq >>= 4; } while (uq);
                    break;
                default:
                    cp = "bug in vfprintf: bad base"; size = strlen(cp); goto skipsize;
                }
            }
            if (base == 1 && flags & 0x200) cp = add_separators(buf, cp, buf + 348, &size);
            else size = buf + 348 - cp;
skipsize:   break;
        default:
            if (ch == 0) goto done;
            cp = buf; *cp = ch; size = 1; sign = 0;
            break;
        }
        realsz = dprec > size ? dprec : size;
        if (sign) realsz++; else if (flags & 2) realsz += 2;
        if ((flags & 0x84) == 0) PAD(width - realsz, D_08A26778);
        if (sign) put(fp, &sign, 1)
        else if (flags & 2) { ox[0] = '0'; ox[1] = ch; put(fp, ox, 2); }
        if ((flags & 0x84) == 0x80) PAD(width - realsz, D_08A26788);
        PAD(dprec - size, D_08A26788);
        put(fp, cp, size);
        if (flags & 4) PAD(width - realsz, D_08A26778);
        ret += width > realsz ? width : realsz;
    }
done:
    if (!(fp->_flags & 0x200)) { _vfwrite(fp->_file, 0, 0, 1); if (ret > 0) fp->_offset += ret; }
    return ret;
}
