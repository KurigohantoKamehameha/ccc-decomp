typedef char *va_list;
extern char *__va_funcx(int, va_list, ...);
#define va_start(ap,N) ap = __va_funcx(2,(char *) &N)
#define va_end(ap) ((void) 0)
#define INT_MAX 2147483647
#define __SWR 0x0008
#define __SSTR 0x0200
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
extern struct _reent *_impure_ptr;
int vfprintf(FILE *, const char *, va_list);
int sprintf(char *str, const char *fmt, ...)
{
    int ret;
    va_list ap;
    FILE f;
    f._flags = __SWR | __SSTR;
    f._bf._base = f._p = (unsigned char *)str;
    f._bf._size = f._w = INT_MAX;
    f._data = _impure_ptr;
    va_start(ap, fmt);
    ret = vfprintf(&f, fmt, ap);
    va_end(ap);
    *f._p = 0;
    return ret;
}
