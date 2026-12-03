typedef int __int32_t;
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
union __dmath
{
  __uint32_t i[2];
  double d;
};
struct exception
{
  int type;
  char *name;
  double arg1;
  double arg2;
  double retval;
  int err;
};
enum __fdlibm_version
{
  __fdlibm_ieee = -1,
  __fdlibm_svid,
  __fdlibm_xopen,
  __fdlibm_posix
};
extern double func_089922FC (double,double);
typedef union
{
  double value;
  struct
  {
    __uint32_t lsw;
    __uint32_t msw;
  } parts;
} ieee_double_shape_type;
typedef union
{
  float value;
  __uint32_t word;
} ieee_float_shape_type;
static const double one = 1.0, Zero[] = {0.0, -0.0,};
 double func_089922FC(double x, double y)
{
 __int32_t n,hx,hy,hz,ix,iy,sx,i;
 __uint32_t lx,ly,lz;
 do { ieee_double_shape_type ew_u; ew_u.value = (x); (hx) = ew_u.parts.msw; (lx) = ew_u.parts.lsw; } while (0);
 do { ieee_double_shape_type ew_u; ew_u.value = (y); (hy) = ew_u.parts.msw; (ly) = ew_u.parts.lsw; } while (0);
 sx = hx&0x80000000;
 hx ^=sx;
 hy &= 0x7fffffff;
 if((hy|ly)==0||(hx>=0x7ff00000)||
   ((hy|((ly|-ly)>>31))>0x7ff00000))
     return (x*y)/(x*y);
 if(hx<=hy) {
     if((hx<hy)||(lx<ly)) return x;
     if(lx==ly)
  return Zero[(__uint32_t)sx>>31];
 }
 if(hx<0x00100000) {
     if(hx==0) {
  for (ix = -1043, i=lx; i>0; i<<=1) ix -=1;
     } else {
  for (ix = -1022,i=(hx<<11); i>0; i<<=1) ix -=1;
     }
 } else ix = (hx>>20)-1023;
 if(hy<0x00100000) {
     if(hy==0) {
  for (iy = -1043, i=ly; i>0; i<<=1) iy -=1;
     } else {
  for (iy = -1022,i=(hy<<11); i>0; i<<=1) iy -=1;
     }
 } else iy = (hy>>20)-1023;
 if(ix >= -1022)
     hx = 0x00100000|(0x000fffff&hx);
 else {
     n = -1022-ix;
     if(n<=31) {
         hx = (hx<<n)|(lx>>(32-n));
         lx <<= n;
     } else {
  hx = lx<<(n-32);
  lx = 0;
     }
 }
 if(iy >= -1022)
     hy = 0x00100000|(0x000fffff&hy);
 else {
     n = -1022-iy;
     if(n<=31) {
         hy = (hy<<n)|(ly>>(32-n));
         ly <<= n;
     } else {
  hy = ly<<(n-32);
  ly = 0;
     }
 }
 n = ix - iy;
 while(n--) {
     hz=hx-hy;lz=lx-ly; if(lx<ly) hz -= 1;
     if(hz<0){hx = hx+hx+(lx>>31); lx = lx+lx;}
     else {
      if((hz|lz)==0)
      return Zero[(__uint32_t)sx>>31];
      hx = hz+hz+(lz>>31); lx = lz+lz;
     }
 }
 hz=hx-hy;lz=lx-ly; if(lx<ly) hz -= 1;
 if(hz>=0) {hx=hz;lx=lz;}
 if((hx|lx)==0)
     return Zero[(__uint32_t)sx>>31];
 while(hx<0x00100000) {
     hx = hx+hx+(lx>>31); lx = lx+lx;
     iy -= 1;
 }
 if(iy>= -1022) {
     hx = ((hx-0x00100000)|((iy+1023)<<20));
     do { ieee_double_shape_type iw_u; iw_u.parts.msw = (hx|sx); iw_u.parts.lsw = (lx); (x) = iw_u.value; } while (0);
 } else {
     n = -1022 - iy;
     if(n<=20) {
  lx = (lx>>n)|((__uint32_t)hx<<(32-n));
  hx >>= n;
     } else if (n<=31) {
  lx = (hx<<(32-n))|(lx>>n); hx = sx;
     } else {
  lx = hx>>(n-32); hx = sx;
     }
     do { ieee_double_shape_type iw_u; iw_u.parts.msw = (hx|sx); iw_u.parts.lsw = (lx); (x) = iw_u.value; } while (0);
     x *= one;
 }
 return x;
}
