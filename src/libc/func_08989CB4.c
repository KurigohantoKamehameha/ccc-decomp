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
extern double func_08989CB4 (double);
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
static const double one = 1.0, tiny=1.0e-300;
 double func_08989CB4(double x)
{
 double z;
 __int32_t sign = (int)0x80000000;
 __uint32_t r,t1,s1,ix1,q1;
 __int32_t ix0,s0,q,m,t,i;
 do { ieee_double_shape_type ew_u; ew_u.value = (x); (ix0) = ew_u.parts.msw; (ix1) = ew_u.parts.lsw; } while (0);
 if((ix0&0x7ff00000)==0x7ff00000) {
     return x*x+x;
 }
 if(ix0<=0) {
     if(((ix0&(~sign))|ix1)==0) return x;
     else if(ix0<0)
  return (x-x)/(x-x);
 }
 m = (ix0>>20);
 if(m==0) {
     while(ix0==0) {
  m -= 21;
  ix0 |= (ix1>>11); ix1 <<= 21;
     }
     for(i=0;(ix0&0x00100000)==0;i++) ix0<<=1;
     m -= i-1;
     ix0 |= (ix1>>(32-i));
     ix1 <<= i;
 }
 m -= 1023;
 ix0 = (ix0&0x000fffff)|0x00100000;
 if(m&1){
     ix0 += ix0 + ((ix1&sign)>>31);
     ix1 += ix1;
 }
 m >>= 1;
 ix0 += ix0 + ((ix1&sign)>>31);
 ix1 += ix1;
 q = q1 = s0 = s1 = 0;
 r = 0x00200000;
 while(r!=0) {
     t = s0+r;
     if(t<=ix0) {
  s0 = t+r;
  ix0 -= t;
  q += r;
     }
     ix0 += ix0 + ((ix1&sign)>>31);
     ix1 += ix1;
     r>>=1;
 }
 r = sign;
 while(r!=0) {
     t1 = s1+r;
     t = s0;
     if((t<ix0)||((t==ix0)&&(t1<=ix1))) {
  s1 = t1+r;
  if(((t1&sign)==sign)&&(s1&sign)==0) s0 += 1;
  ix0 -= t;
  if (ix1 < t1) ix0 -= 1;
  ix1 -= t1;
  q1 += r;
     }
     ix0 += ix0 + ((ix1&sign)>>31);
     ix1 += ix1;
     r>>=1;
 }
 if((ix0|ix1)!=0) {
     z = one-tiny;
     if (z>=one) {
         z = one+tiny;
         if (q1==(__uint32_t)0xffffffff) { q1=0; q += 1;}
  else if (z>one) {
      if (q1==(__uint32_t)0xfffffffe) q+=1;
      q1+=2;
  } else
             q1 += (q1&1);
     }
 }
 ix0 = (q>>1)+0x3fe00000;
 ix1 = q1>>1;
 if ((q&1)==1) ix1 |= sign;
 ix0 += (m <<20);
 do { ieee_double_shape_type iw_u; iw_u.parts.msw = (ix0); iw_u.parts.lsw = (ix1); (z) = iw_u.value; } while (0);
 return z;
}
