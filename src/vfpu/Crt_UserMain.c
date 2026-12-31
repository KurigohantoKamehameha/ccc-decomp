#include "game/ref.h"
#include "game/unsized.h"
typedef unsigned int size_t;
typedef struct Mbstate { int count; int value; } Mbstate;
typedef struct Rand48 { unsigned short seed[3]; unsigned short mult[3]; unsigned short add; } Rand48;
typedef struct Tm { int f[9]; } Tm;
typedef struct File { char p[0x5C]; } File;
typedef struct Glue { struct Glue *next; int niobs; File *iobs; } Glue;
typedef struct ExitArgs { void *fnargs[32]; unsigned int fntypes; } ExitArgs;
typedef struct Atexit { struct Atexit *next; int ind; void (*fns[32])(void); ExitArgs args; } Atexit;
typedef struct Reent {
    int err;
    File *in, *out, *errout;
    int inc;
    char emergency[25];
    int category;
    REF(const char) locale;
    int sdidinit;
    void (*cleanup)(struct Reent *);
    REF(void) result;
    int result_k;
    REF(void) p5s;
    void **freelist;
    int cvtlen;
    REF(char) cvtbuf;
    union {
        struct {
            unsigned int unused_rand;
            REF(char) strtok_last;
            char asctime_buf[26];
            Tm localtime_buf;
            int gamma_signgam;
            __extension__ unsigned long long rand_next;
            Rand48 r48;
            Mbstate mblen, mbtowc, wctomb;
            char l64a_buf[8];
            char signal_buf[24];
            int getdate_err;
            Mbstate mbrlen, mbrtowc, mbsrtowcs, wcrtomb, wcsrtombs;
        } state;
        struct { unsigned char *nextf[30]; unsigned int sizes[30]; } unused;
    } n;
    REF(Atexit) atexit;
    Atexit atexit0;
    void (**sig_func)(int);
    Glue glue;
    File sf[3];
    int f37C;
} Reent;
extern int user_heap_ready __attribute__((weak));
extern int user_reent_init(Reent *) __attribute__((weak));
extern int user_reent_attach(int, Reent *) __attribute__((weak));
extern void user_main_cleanup(void) __attribute__((weak));
extern void user_main_prepare(void) __attribute__((weak));
extern int user_main_no_exit __attribute__((weak));
extern char D_08A2120C[UNSIZED];
void *Crt_Sbrk(int);
size_t strlen(const char *);
void *memset(void *, int, size_t);
int Crt_Start(int, void *);
int sceKernelGetModuleIdByAddress(void *);
int func_0898C68C(void (*)(void));
void func_089933CC(void);
void func_089933C4(void);
int Game_Main(int, char **);
void exit(int) __attribute__((noreturn));
int sceKernelExitDeleteThread(int);
int sceKernelExitThread(int);
static inline void SetReent(Reent *r) { __asm__ volatile ("sw %0, 4($26)" : : "r"(r)); }
#define REENT_INIT(x) \
{ \
    int i; \
    char *p, *q; \
    (x)->err = 0; \
    (x)->in = &(x)->sf[0]; \
    (x)->out = &(x)->sf[1]; \
    (x)->errout = &(x)->sf[2]; \
    (x)->inc = 0; \
    q = (x)->emergency; \
    for (i = 0; i < 25; i++) *q++ = 0; \
    (x)->category = 0; \
    (x)->locale = D_08A2120C; \
    (x)->sdidinit = 0; \
    (x)->cleanup = 0; \
    (x)->result = 0; \
    (x)->result_k = 0; \
    (x)->p5s = 0; \
    (x)->freelist = 0; \
    (x)->cvtlen = 0; \
    (x)->cvtbuf = 0; \
    (x)->n.state.unused_rand = 0; \
    (x)->n.state.strtok_last = 0; \
    (x)->n.state.asctime_buf[0] = 0; \
    p = (char *)&(x)->n.state.localtime_buf; \
    for (i = 0; i < sizeof(Tm); i++) p[i] = 0; \
    (x)->n.state.gamma_signgam = 0; \
    (x)->n.state.rand_next = 1; \
    (x)->n.state.r48.seed[0] = 0x330E; \
    (x)->n.state.r48.seed[1] = 0xABCD; \
    (x)->n.state.r48.seed[2] = 0x1234; \
    (x)->n.state.r48.mult[0] = 0xE66D; \
    (x)->n.state.r48.mult[1] = 0xDEEC; \
    (x)->n.state.r48.mult[2] = 5; \
    (x)->n.state.r48.add = 0xB; \
    (x)->n.state.mblen.count = 0; \
    (x)->n.state.mblen.value = 0; \
    (x)->n.state.mbtowc.count = 0; \
    (x)->n.state.mbtowc.value = 0; \
    (x)->n.state.wctomb.count = 0; \
    (x)->n.state.wctomb.value = 0; \
    (x)->n.state.mbrlen.count = 0; \
    (x)->n.state.mbrlen.value = 0; \
    (x)->n.state.mbrtowc.count = 0; \
    (x)->n.state.mbrtowc.value = 0; \
    (x)->n.state.mbsrtowcs.count = 0; \
    (x)->n.state.mbsrtowcs.value = 0; \
    (x)->n.state.wcrtomb.count = 0; \
    (x)->n.state.wcrtomb.value = 0; \
    (x)->n.state.wcsrtombs.count = 0; \
    (x)->n.state.wcsrtombs.value = 0; \
    (x)->n.state.l64a_buf[0] = 0; \
    (x)->n.state.signal_buf[0] = 0; \
    (x)->n.state.getdate_err = 0; \
    (x)->atexit = 0; \
    (x)->atexit0.next = 0; \
    (x)->atexit0.ind = 0; \
    (x)->atexit0.fns[0] = 0; \
    (x)->atexit0.args.fntypes = 0; \
    (x)->atexit0.args.fnargs[0] = 0; \
    (x)->sig_func = 0; \
    (x)->glue.next = 0; \
    (x)->glue.niobs = 0; \
    (x)->glue.iobs = 0; \
    memset(&(x)->sf, 0, sizeof((x)->sf)); \
}
int Crt_UserMain(int args, void *argp)
{
    char *argv[24];
    Reent reent;
    int argc;
    char *p;
    int ret;
    Reent *r = &reent;
    if (!&user_heap_ready || !user_heap_ready) Crt_Sbrk(0);
    argc = 0;
    p = argp;
    while (p - (char *)argp < args) {
        argv[argc] = p;
        p += strlen(p) + 1;
        if (++argc >= 20) break;
    }
    argv[argc] = 0;
    if (user_reent_init) {
        int id;
        user_reent_init(r);
        id = sceKernelGetModuleIdByAddress(Crt_Start);
        if (user_reent_attach(id, r) < 0) {
            sceKernelExitThread(1);
            return 1;
        }
    } else {
        REENT_INIT(r)
        r->f37C = 0;
    }
    SetReent(r);
    func_0898C68C(func_089933CC);
    func_089933C4();
    if (user_main_prepare && user_main_cleanup) {
        func_0898C68C(user_main_cleanup);
        user_main_prepare();
    }
    ret = Game_Main(argc, argv);
    if (&user_main_no_exit && user_main_no_exit) sceKernelExitDeleteThread(ret);
    exit(ret);
}
