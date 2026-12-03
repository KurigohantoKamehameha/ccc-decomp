typedef char *va_list;
extern char *__va_funcx(int, va_list, ...);
#define va_start(ap,N) ap = __va_funcx(2,(char *) &N)
#define va_end(ap) ((void) 0)
struct _reent;
typedef struct __sFILE { char pad[0x54]; struct _reent *_data; } FILE;
struct _reent { int _errno; FILE *_stdin, *_stdout, *_stderr; };
extern struct _reent *_impure_ptr;
int vfprintf(FILE *, const char *, va_list);
int printf(const char *fmt, ...)
{
    int ret;
    va_list ap;
    va_start(ap, fmt);
    _impure_ptr->_stdout->_data = _impure_ptr;
    ret = vfprintf(_impure_ptr->_stdout, fmt, ap);
    va_end(ap);
    return ret;
}
