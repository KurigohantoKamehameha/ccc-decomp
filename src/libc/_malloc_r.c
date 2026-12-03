typedef unsigned int size_t;
typedef unsigned int __uint32_t;
typedef long time_t;
struct timespec {
  time_t tv_sec;
  long tv_nsec;
};
struct itimerspec {
  struct timespec it_interval;
  struct timespec it_value;
};
typedef long fd_mask;
typedef struct _types_fd_set {
 fd_mask fds_bits[(((64)+(((sizeof (fd_mask) * 8))-1))/((sizeof (fd_mask) * 8)))];
} _types_fd_set;
struct tm
{
  int tm_sec;
  int tm_min;
  int tm_hour;
  int tm_mday;
  int tm_mon;
  int tm_year;
  int tm_wday;
  int tm_yday;
  int tm_isdst;
};
typedef __uint32_t __ULong;
struct _glue
{
  struct _glue *_next;
  int _niobs;
  struct __sFILE *_iobs;
};
struct _Bigint
{
  struct _Bigint *_next;
  int _k, _maxwds, _sign, _wds;
  __ULong _x[1];
};
struct _atexit {
 struct _atexit *_next;
 int _ind;
 void (*_fns[32])(void);
};
struct __sbuf {
 unsigned char *_base;
 int _size;
};
typedef long _fpos_t;
struct __sFILE {
  unsigned char *_p;
  int _r;
  int _w;
  short _flags;
  short _file;
  struct __sbuf _bf;
  int _lbfsize;
  void * _cookie;
  int (*_read) (void * _cookie, char *_buf, int _n);
  int (*_write) (void * _cookie, const char *_buf, int _n);
  _fpos_t (*_seek) (void * _cookie, _fpos_t _offset, int _whence);
  int (*_close) (void * _cookie);
  struct __sbuf _ub;
  unsigned char *_up;
  int _ur;
  unsigned char _ubuf[3];
  unsigned char _nbuf[1];
  struct __sbuf _lb;
  int _blksize;
  int _offset;
  struct _reent *_data;
};
struct _reent
{
  int _errno;
  struct __sFILE *_stdin, *_stdout, *_stderr;
  int _inc;
  char _emergency[25];
  int _current_category;
  const char *_current_locale;
  int __sdidinit;
  void (*__cleanup) (struct _reent *);
  struct _Bigint *_result;
  int _result_k;
  struct _Bigint *_p5s;
  struct _Bigint **_freelist;
  int _cvtlen;
  char *_cvtbuf;
  union
    {
      struct
        {
          unsigned int _unused_rand;
          char * _strtok_last;
          char _asctime_buf[26];
          struct tm _localtime_buf;
          int _gamma_signgam;
          __extension__ unsigned long long _rand_next;
        } _reent;
      struct
        {
          unsigned char * _nextf[30];
          unsigned int _nmalloc[30];
        } _unused;
    } _new;
  struct _atexit *_atexit;
  struct _atexit _atexit0;
  void (**(_sig_func))(int);
  struct _glue __sglue;
  struct __sFILE __sf[3];
};
struct stat;
struct tms;
struct timeval;
struct timezone;
extern void *_sbrk_r (struct _reent *, size_t);
extern void __malloc_lock(struct _reent *);
extern void __malloc_unlock(struct _reent *);
long sysconf (int __name );
int _close (int __fildes );
int _read (int __fildes, void *__buf, size_t __nbyte );
int _write (int __fildes, const void *__buf, size_t __nbyte );
long sysconf (int __name);
struct mallinfo {
  int arena;
  int ordblks;
  int smblks;
  int hblks;
  int hblkhd;
  int usmblks;
  int fsmblks;
  int uordblks;
  int fordblks;
  int keepcost;
};
void* _malloc_r(struct _reent *reent_ptr, size_t);
void _free_r(struct _reent *reent_ptr, void*);
struct malloc_chunk
{
  size_t prev_size;
  size_t size;
  struct malloc_chunk* fd;
  struct malloc_chunk* bk;
};
typedef struct malloc_chunk* mchunkptr;
typedef struct malloc_chunk* mbinptr;
 mbinptr D_08A2C040[128 * 2 + 2] = {
 0, 0,
 ((mbinptr)((char*)&(D_08A2C040[2*(0) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(0) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(1) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(1) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(2) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(2) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(3) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(3) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(4) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(4) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(5) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(5) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(6) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(6) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(7) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(7) + 2]) - 2*(sizeof(size_t)))),
 ((mbinptr)((char*)&(D_08A2C040[2*(8) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(8) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(9) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(9) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(10) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(10) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(11) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(11) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(12) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(12) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(13) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(13) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(14) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(14) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(15) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(15) + 2]) - 2*(sizeof(size_t)))),
 ((mbinptr)((char*)&(D_08A2C040[2*(16) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(16) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(17) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(17) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(18) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(18) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(19) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(19) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(20) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(20) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(21) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(21) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(22) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(22) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(23) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(23) + 2]) - 2*(sizeof(size_t)))),
 ((mbinptr)((char*)&(D_08A2C040[2*(24) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(24) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(25) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(25) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(26) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(26) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(27) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(27) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(28) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(28) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(29) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(29) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(30) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(30) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(31) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(31) + 2]) - 2*(sizeof(size_t)))),
 ((mbinptr)((char*)&(D_08A2C040[2*(32) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(32) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(33) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(33) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(34) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(34) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(35) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(35) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(36) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(36) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(37) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(37) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(38) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(38) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(39) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(39) + 2]) - 2*(sizeof(size_t)))),
 ((mbinptr)((char*)&(D_08A2C040[2*(40) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(40) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(41) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(41) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(42) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(42) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(43) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(43) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(44) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(44) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(45) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(45) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(46) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(46) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(47) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(47) + 2]) - 2*(sizeof(size_t)))),
 ((mbinptr)((char*)&(D_08A2C040[2*(48) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(48) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(49) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(49) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(50) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(50) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(51) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(51) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(52) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(52) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(53) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(53) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(54) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(54) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(55) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(55) + 2]) - 2*(sizeof(size_t)))),
 ((mbinptr)((char*)&(D_08A2C040[2*(56) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(56) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(57) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(57) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(58) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(58) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(59) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(59) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(60) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(60) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(61) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(61) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(62) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(62) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(63) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(63) + 2]) - 2*(sizeof(size_t)))),
 ((mbinptr)((char*)&(D_08A2C040[2*(64) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(64) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(65) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(65) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(66) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(66) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(67) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(67) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(68) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(68) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(69) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(69) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(70) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(70) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(71) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(71) + 2]) - 2*(sizeof(size_t)))),
 ((mbinptr)((char*)&(D_08A2C040[2*(72) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(72) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(73) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(73) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(74) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(74) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(75) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(75) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(76) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(76) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(77) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(77) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(78) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(78) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(79) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(79) + 2]) - 2*(sizeof(size_t)))),
 ((mbinptr)((char*)&(D_08A2C040[2*(80) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(80) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(81) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(81) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(82) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(82) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(83) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(83) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(84) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(84) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(85) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(85) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(86) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(86) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(87) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(87) + 2]) - 2*(sizeof(size_t)))),
 ((mbinptr)((char*)&(D_08A2C040[2*(88) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(88) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(89) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(89) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(90) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(90) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(91) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(91) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(92) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(92) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(93) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(93) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(94) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(94) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(95) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(95) + 2]) - 2*(sizeof(size_t)))),
 ((mbinptr)((char*)&(D_08A2C040[2*(96) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(96) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(97) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(97) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(98) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(98) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(99) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(99) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(100) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(100) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(101) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(101) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(102) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(102) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(103) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(103) + 2]) - 2*(sizeof(size_t)))),
 ((mbinptr)((char*)&(D_08A2C040[2*(104) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(104) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(105) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(105) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(106) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(106) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(107) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(107) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(108) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(108) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(109) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(109) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(110) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(110) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(111) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(111) + 2]) - 2*(sizeof(size_t)))),
 ((mbinptr)((char*)&(D_08A2C040[2*(112) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(112) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(113) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(113) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(114) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(114) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(115) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(115) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(116) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(116) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(117) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(117) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(118) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(118) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(119) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(119) + 2]) - 2*(sizeof(size_t)))),
 ((mbinptr)((char*)&(D_08A2C040[2*(120) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(120) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(121) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(121) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(122) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(122) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(123) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(123) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(124) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(124) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(125) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(125) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(126) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(126) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(127) + 2]) - 2*(sizeof(size_t)))), ((mbinptr)((char*)&(D_08A2C040[2*(127) + 2]) - 2*(sizeof(size_t))))
};
 unsigned long __malloc_trim_threshold = (128L * 1024L);
 unsigned long __malloc_top_pad = (0);
 char* __malloc_sbrk_base = (char*)(-1);
 unsigned long __malloc_max_sbrked_mem = 0;
 unsigned long __malloc_max_total_mem = 0;
 struct mallinfo __malloc_current_mallinfo = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
static void malloc_extend_top(struct _reent *reent_ptr, size_t nb)
{
  char* brk;
  size_t front_misalign;
  size_t correction;
  char* new_brk;
  size_t top_size;
  mchunkptr old_top = (((mbinptr)((char*)&(D_08A2C040[2*(0) + 2]) - 2*(sizeof(size_t))))->fd);
  size_t old_top_size = ((old_top)->size & ~((0x1|0x2)));
  char* old_end = (char*)(((mchunkptr)(((char*)(old_top)) + (old_top_size))));
  size_t sbrk_size = nb + __malloc_top_pad + (sizeof(struct malloc_chunk));
  unsigned long pagesz = (4096);
  if (__malloc_sbrk_base != (char*)(-1))
    sbrk_size = (sbrk_size + (pagesz - 1)) & ~(pagesz - 1);
  brk = (char*)(_sbrk_r(reent_ptr, (sbrk_size)));
  if (brk == (char*)(-1) ||
      (brk < old_end && old_top != ((mchunkptr)(((mbinptr)((char*)&(D_08A2C040[2*(0) + 2]) - 2*(sizeof(size_t))))))))
    return;
  (__malloc_current_mallinfo.arena) += sbrk_size;
  if (brk == old_end)
  {
    top_size = sbrk_size + old_top_size;
    (((((mbinptr)((char*)&(D_08A2C040[2*(0) + 2]) - 2*(sizeof(size_t))))->fd))->size = (top_size | 0x1));
  }
  else
  {
    if (__malloc_sbrk_base == (char*)(-1))
      __malloc_sbrk_base = brk;
    else
      (__malloc_current_mallinfo.arena) += brk - (char*)old_end;
    front_misalign = (unsigned long)((void*)((char*)(brk) + 2*(sizeof(size_t)))) & (16 - 1);
    if (front_misalign > 0)
    {
      correction = (16) - front_misalign;
      brk += correction;
    }
    else
      correction = 0;
    correction += pagesz - ((unsigned long)(brk + sbrk_size) & (pagesz - 1));
    new_brk = (char*)(_sbrk_r(reent_ptr, (correction)));
    if (new_brk == (char*)(-1)) return;
    (__malloc_current_mallinfo.arena) += correction;
    (((mbinptr)((char*)&(D_08A2C040[2*(0) + 2]) - 2*(sizeof(size_t))))->fd) = (mchunkptr)brk;
    top_size = new_brk - brk + correction;
    (((((mbinptr)((char*)&(D_08A2C040[2*(0) + 2]) - 2*(sizeof(size_t))))->fd))->size = (top_size | 0x1));
    if (old_top != ((mchunkptr)(((mbinptr)((char*)&(D_08A2C040[2*(0) + 2]) - 2*(sizeof(size_t)))))))
    {
      if (old_top_size < (sizeof(struct malloc_chunk)))
      {
        (((((mbinptr)((char*)&(D_08A2C040[2*(0) + 2]) - 2*(sizeof(size_t))))->fd))->size = (0x1));
        return;
      }
      old_top_size = (old_top_size - 3*(sizeof(size_t))) & ~(16 - 1);
      ((old_top)->size = (((old_top)->size & 0x1) | (old_top_size)));
      ((mchunkptr)(((char*)(old_top)) + (old_top_size)))->size =
        (sizeof(size_t))|0x1;
      ((mchunkptr)(((char*)(old_top)) + (old_top_size + (sizeof(size_t)))))->size =
        (sizeof(size_t))|0x1;
      if (old_top_size >= (sizeof(struct malloc_chunk)))
        _free_r(reent_ptr, ((void*)((char*)(old_top) + 2*(sizeof(size_t)))));
    }
  }
  if ((unsigned long)(__malloc_current_mallinfo.arena) > (unsigned long)__malloc_max_sbrked_mem)
    __malloc_max_sbrked_mem = (__malloc_current_mallinfo.arena);
  if ((unsigned long)((__malloc_current_mallinfo.arena)) > (unsigned long)__malloc_max_total_mem)
    __malloc_max_total_mem = (__malloc_current_mallinfo.arena);
  ((void)0);
}
void* _malloc_r(struct _reent *reent_ptr, size_t bytes)
{
  mchunkptr victim;
  size_t victim_size;
  int idx;
  mbinptr bin;
  mchunkptr remainder;
  long remainder_size;
  int remainder_index;
  unsigned long block;
  int startidx;
  mchunkptr fwd;
  mchunkptr bck;
  mbinptr q;
  size_t nb = (((long)((bytes) + ((sizeof(size_t)) + (16 - 1))) < (long)((sizeof(struct malloc_chunk)) + (16 - 1))) ? (((sizeof(struct malloc_chunk)) + (16 - 1)) & ~((16 - 1))) : (((bytes) + ((sizeof(size_t)) + (16 - 1))) & ~((16 - 1))));
  __malloc_lock(reent_ptr);
  if ((nb < 512 - 8))
  {
    idx = (((unsigned long)(nb)) >> 3);
    q = ((mbinptr)((char*)&(D_08A2C040[2*(idx) + 2]) - 2*(sizeof(size_t))));
    victim = ((q)->bk);
    if (victim != q)
    {
      victim_size = ((victim)->size & ~((0x1|0x2)));
      { bck = victim->bk; fwd = victim->fd; fwd->bk = bck; bck->fd = fwd; };
      (((mchunkptr)(((char*)(victim)) + (victim_size)))->size |= 0x1);
      ;
      __malloc_unlock(reent_ptr);
      return ((void*)((char*)(victim) + 2*(sizeof(size_t))));
    }
    idx += 2;
  }
  else
  {
    idx = (((((unsigned long)(nb)) >> 9) == 0) ? (((unsigned long)(nb)) >> 3): ((((unsigned long)(nb)) >> 9) <= 4) ? 56 + (((unsigned long)(nb)) >> 6): ((((unsigned long)(nb)) >> 9) <= 20) ? 91 + (((unsigned long)(nb)) >> 9): ((((unsigned long)(nb)) >> 9) <= 84) ? 110 + (((unsigned long)(nb)) >> 12): ((((unsigned long)(nb)) >> 9) <= 340) ? 119 + (((unsigned long)(nb)) >> 15): ((((unsigned long)(nb)) >> 9) <= 1364) ? 124 + (((unsigned long)(nb)) >> 18): 126);
    bin = ((mbinptr)((char*)&(D_08A2C040[2*(idx) + 2]) - 2*(sizeof(size_t))));
    for (victim = ((bin)->bk); victim != bin; victim = victim->bk)
    {
      victim_size = ((victim)->size & ~((0x1|0x2)));
      remainder_size = ( (long)(victim_size - nb) );
      if (remainder_size >= (long)(sizeof(struct malloc_chunk)))
      {
        --idx;
        break;
      }
      else if (remainder_size >= 0)
      {
        { bck = victim->bk; fwd = victim->fd; fwd->bk = bck; bck->fd = fwd; };
        (((mchunkptr)(((char*)(victim)) + (victim_size)))->size |= 0x1);
        ;
 __malloc_unlock(reent_ptr);
        return ((void*)((char*)(victim) + 2*(sizeof(size_t))));
      }
    }
    ++idx;
  }
  if ( (victim = (((mbinptr)((char*)&(D_08A2C040[2*(1) + 2]) - 2*(sizeof(size_t)))))->fd) != (((mbinptr)((char*)&(D_08A2C040[2*(1) + 2]) - 2*(sizeof(size_t))))))
  {
    victim_size = ((victim)->size & ~((0x1|0x2)));
    remainder_size = ( (long)(victim_size - nb) );
    if (remainder_size >= (long)(sizeof(struct malloc_chunk)))
    {
      remainder = ((mchunkptr)(((char*)(victim)) + (nb)));
      ((victim)->size = (nb | 0x1));
      { (((mbinptr)((char*)&(D_08A2C040[2*(1) + 2]) - 2*(sizeof(size_t)))))->fd = (((mbinptr)((char*)&(D_08A2C040[2*(1) + 2]) - 2*(sizeof(size_t)))))->bk = remainder; remainder->fd = remainder->bk = (((mbinptr)((char*)&(D_08A2C040[2*(1) + 2]) - 2*(sizeof(size_t))))); };
      ((remainder)->size = (remainder_size | 0x1));
      (((mchunkptr)((char*)(remainder) + (remainder_size)))->prev_size = (remainder_size));
      ;
      __malloc_unlock(reent_ptr);
      return ((void*)((char*)(victim) + 2*(sizeof(size_t))));
    }
    ((((mbinptr)((char*)&(D_08A2C040[2*(1) + 2]) - 2*(sizeof(size_t)))))->fd = (((mbinptr)((char*)&(D_08A2C040[2*(1) + 2]) - 2*(sizeof(size_t)))))->bk = (((mbinptr)((char*)&(D_08A2C040[2*(1) + 2]) - 2*(sizeof(size_t))))));
    if (remainder_size >= 0)
    {
      (((mchunkptr)(((char*)(victim)) + (victim_size)))->size |= 0x1);
      ;
      __malloc_unlock(reent_ptr);
      return ((void*)((char*)(victim) + 2*(sizeof(size_t))));
    }
    { if (victim_size < 512) { remainder_index = (((unsigned long)(victim_size)) >> 3); ((((mbinptr)((char*)&(D_08A2C040[2*(0) + 2]) - 2*(sizeof(size_t))))->size) |= ((unsigned long)1 << (remainder_index / 4))); bck = ((mbinptr)((char*)&(D_08A2C040[2*(remainder_index) + 2]) - 2*(sizeof(size_t)))); fwd = bck->fd; victim->bk = bck; victim->fd = fwd; fwd->bk = bck->fd = victim; } else { remainder_index = (((((unsigned long)(victim_size)) >> 9) == 0) ? (((unsigned long)(victim_size)) >> 3): ((((unsigned long)(victim_size)) >> 9) <= 4) ? 56 + (((unsigned long)(victim_size)) >> 6): ((((unsigned long)(victim_size)) >> 9) <= 20) ? 91 + (((unsigned long)(victim_size)) >> 9): ((((unsigned long)(victim_size)) >> 9) <= 84) ? 110 + (((unsigned long)(victim_size)) >> 12): ((((unsigned long)(victim_size)) >> 9) <= 340) ? 119 + (((unsigned long)(victim_size)) >> 15): ((((unsigned long)(victim_size)) >> 9) <= 1364) ? 124 + (((unsigned long)(victim_size)) >> 18): 126); bck = ((mbinptr)((char*)&(D_08A2C040[2*(remainder_index) + 2]) - 2*(sizeof(size_t)))); fwd = bck->fd; if (fwd == bck) ((((mbinptr)((char*)&(D_08A2C040[2*(0) + 2]) - 2*(sizeof(size_t))))->size) |= ((unsigned long)1 << (remainder_index / 4))); else { while (fwd != bck && victim_size < ((fwd)->size & ~((0x1|0x2)))) fwd = fwd->fd; bck = fwd->bk; } victim->bk = bck; victim->fd = fwd; fwd->bk = bck->fd = victim; } };
  }
  if ( (block = ((unsigned long)1 << (idx / 4))) <= (((mbinptr)((char*)&(D_08A2C040[2*(0) + 2]) - 2*(sizeof(size_t))))->size))
  {
    if ( (block & (((mbinptr)((char*)&(D_08A2C040[2*(0) + 2]) - 2*(sizeof(size_t))))->size)) == 0)
    {
      idx = (idx & ~(4 - 1)) + 4;
      block <<= 1;
      while ((block & (((mbinptr)((char*)&(D_08A2C040[2*(0) + 2]) - 2*(sizeof(size_t))))->size)) == 0)
      {
        idx += 4;
        block <<= 1;
      }
    }
    for (;;)
    {
      startidx = idx;
      q = bin = ((mbinptr)((char*)&(D_08A2C040[2*(idx) + 2]) - 2*(sizeof(size_t))));
      do
      {
        for (victim = ((bin)->bk); victim != bin; victim = victim->bk)
        {
          victim_size = ((victim)->size & ~((0x1|0x2)));
          remainder_size = ( (long)(victim_size - nb) );
          if (remainder_size >= (long)(sizeof(struct malloc_chunk)))
          {
            remainder = ((mchunkptr)(((char*)(victim)) + (nb)));
            ((victim)->size = (nb | 0x1));
            { bck = victim->bk; fwd = victim->fd; fwd->bk = bck; bck->fd = fwd; };
            { (((mbinptr)((char*)&(D_08A2C040[2*(1) + 2]) - 2*(sizeof(size_t)))))->fd = (((mbinptr)((char*)&(D_08A2C040[2*(1) + 2]) - 2*(sizeof(size_t)))))->bk = remainder; remainder->fd = remainder->bk = (((mbinptr)((char*)&(D_08A2C040[2*(1) + 2]) - 2*(sizeof(size_t))))); };
            ((remainder)->size = (remainder_size | 0x1));
            (((mchunkptr)((char*)(remainder) + (remainder_size)))->prev_size = (remainder_size));
            ;
     __malloc_unlock(reent_ptr);
            return ((void*)((char*)(victim) + 2*(sizeof(size_t))));
          }
          else if (remainder_size >= 0)
          {
            (((mchunkptr)(((char*)(victim)) + (victim_size)))->size |= 0x1);
            { bck = victim->bk; fwd = victim->fd; fwd->bk = bck; bck->fd = fwd; };
            ;
     __malloc_unlock(reent_ptr);
            return ((void*)((char*)(victim) + 2*(sizeof(size_t))));
          }
        }
       bin = ((mbinptr)((char*)(bin) + 2 * sizeof(mbinptr)));
       if (idx < (512 / 8) - 1)
         {
           bin = ((mbinptr)((char*)(bin) + 2 * sizeof(mbinptr)));
           ++idx;
         }
      } while ((++idx & (4 - 1)) != 0);
      do
      {
        if ((startidx & (4 - 1)) == 0)
        {
          (((mbinptr)((char*)&(D_08A2C040[2*(0) + 2]) - 2*(sizeof(size_t))))->size) &= ~block;
          break;
        }
        --startidx;
       q = ((mbinptr)((char*)(q) - 2 * sizeof(mbinptr)));
      } while (((q)->fd) == q);
      if ( (block <<= 1) <= (((mbinptr)((char*)&(D_08A2C040[2*(0) + 2]) - 2*(sizeof(size_t))))->size) && (block != 0) )
      {
        while ((block & (((mbinptr)((char*)&(D_08A2C040[2*(0) + 2]) - 2*(sizeof(size_t))))->size)) == 0)
        {
          idx += 4;
          block <<= 1;
        }
      }
      else
        break;
    }
  }
  remainder_size = ( (long)((((((mbinptr)((char*)&(D_08A2C040[2*(0) + 2]) - 2*(sizeof(size_t))))->fd))->size & ~((0x1|0x2))) - nb) );
  if ((((((mbinptr)((char*)&(D_08A2C040[2*(0) + 2]) - 2*(sizeof(size_t))))->fd))->size & ~((0x1|0x2))) < nb || remainder_size < (long)(sizeof(struct malloc_chunk)))
  {
    malloc_extend_top(reent_ptr, nb);
    remainder_size = ( (long)((((((mbinptr)((char*)&(D_08A2C040[2*(0) + 2]) - 2*(sizeof(size_t))))->fd))->size & ~((0x1|0x2))) - nb) );
    if ((((((mbinptr)((char*)&(D_08A2C040[2*(0) + 2]) - 2*(sizeof(size_t))))->fd))->size & ~((0x1|0x2))) < nb || remainder_size < (long)(sizeof(struct malloc_chunk)))
    {
      __malloc_unlock(reent_ptr);
      return 0;
    }
  }
  victim = (((mbinptr)((char*)&(D_08A2C040[2*(0) + 2]) - 2*(sizeof(size_t))))->fd);
  ((victim)->size = (nb | 0x1));
  (((mbinptr)((char*)&(D_08A2C040[2*(0) + 2]) - 2*(sizeof(size_t))))->fd) = ((mchunkptr)(((char*)(victim)) + (nb)));
  (((((mbinptr)((char*)&(D_08A2C040[2*(0) + 2]) - 2*(sizeof(size_t))))->fd))->size = (remainder_size | 0x1));
  ;
  __malloc_unlock(reent_ptr);
  return ((void*)((char*)(victim) + 2*(sizeof(size_t))));
}
