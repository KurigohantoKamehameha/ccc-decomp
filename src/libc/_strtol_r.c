#include "game/unsized.h"
typedef unsigned int __uint32_t;
extern const char _ctype_[UNSIZED];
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
extern struct _reent *_impure_ptr ;
typedef struct
{
  int quot;
  int rem;
} div_t;
typedef struct
{
  long quot;
  long rem;
} ldiv_t;
long strtol (const char *__n, char **_end_PTR, int __base);
struct stat;
struct tms;
struct timeval;
struct timezone;
long
_strtol_r(struct _reent *rptr , const char *nptr , char **endptr , int base)
{
 register const char *s = nptr;
 register unsigned long acc;
 register int c;
 register unsigned long cutoff;
 register int neg = 0, any, cutlim;
 do {
  c = *s++;
 } while (((_ctype_+1)[(unsigned)(c)]&010));
 if (c == '-') {
  neg = 1;
  c = *s++;
 } else if (c == '+')
  c = *s++;
 if ((base == 0 || base == 16) &&
     c == '0' && (*s == 'x' || *s == 'X')) {
  c = s[1];
  s += 2;
  base = 16;
 }
 if (base == 0)
  base = c == '0' ? 8 : 10;
 cutoff = neg ? -(unsigned long)(-2147483647L-1L) : 2147483647L;
 cutlim = cutoff % (unsigned long)base;
 cutoff /= (unsigned long)base;
 for (acc = 0, any = 0;; c = *s++) {
  if (((_ctype_+1)[(unsigned)(c)]&04))
   c -= '0';
  else if (((_ctype_+1)[(unsigned)(c)]&(01|02)))
   c -= ((_ctype_+1)[(unsigned)(c)]&01) ? 'A' - 10 : 'a' - 10;
  else
   break;
  if (c >= base)
   break;
               if (any < 0 || acc > cutoff || (acc == cutoff && c > cutlim))
   any = -1;
  else {
   any = 1;
   acc *= base;
   acc += c;
  }
 }
 if (any < 0) {
  acc = neg ? (-2147483647L-1L) : 2147483647L;
  rptr->_errno = 34;
 } else if (neg)
  acc = -acc;
 if (endptr != 0)
  *endptr = (char *) (any ? s - 1 : nptr);
 return (acc);
}
long
strtol(const char *s , char **ptr , int base)
{
 return _strtol_r (_impure_ptr, s, ptr, base);
}
