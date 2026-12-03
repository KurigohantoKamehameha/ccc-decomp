typedef char *va_list;
extern char *__va_funcx(int, va_list, ...);
#define va_start(ap,N) ap = __va_funcx(2,(char *) &N)
struct _reent;
struct __sbuf { unsigned char *_base; int _size; };
typedef struct __sFILE {
    unsigned char *_p;
    int _r;
    int _w;
    short _flags;
    short _file;
    struct __sbuf _bf;
    int _lbfsize;
    void *_cookie;
    int (*_read)(void *, char *, int);
    int (*_write)(void *, const char *, int);
    int (*_seek)(void *, int, int);
    int (*_close)(void *);
    struct __sbuf _ub;
    unsigned char *_up;
    int _ur;
    unsigned char _ubuf[3];
    unsigned char _nbuf[1];
    struct __sbuf _lb;
    int _blksize;
    int _offset;
    struct _reent *_data;
} FILE;
struct _reent { int _errno; FILE *_stdin, *_stdout, *_stderr; };
int vfprintf(FILE *, const char *, va_list);
int _vfprintf_r(struct _reent *, FILE *, const char *, va_list);
int _vfiprintf_r(struct _reent *, FILE *, const char *, va_list);
int vfprintf(FILE *fp, const char *fmt, va_list ap)
{
    const char *p = fmt;
    while (*p != 0) {
        if (*p == '%' && p[1] != 0) {
            p++;
            while (*p < 'A' && p[1] != 0)
                p++;
            switch (*p) {
            case 'E':
            case 'G':
            case 'L':
            case 'e':
            case 'f':
            case 'g':
                return _vfprintf_r(fp->_data, fp, fmt, ap);
            }
        }
        p++;
    }
    return _vfiprintf_r(fp->_data, fp, fmt, ap);
}
