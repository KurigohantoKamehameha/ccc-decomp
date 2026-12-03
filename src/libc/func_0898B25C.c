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
extern float func_0898BE24 (float);
extern float func_0898BF58 (float, int);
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
extern int func_0898B25C (float*,float*,int,int,int,const __int32_t*);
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
static const int init_jk[] = {4,7,9};
static const float PIo2[] = {
  1.5703125000e+00,
  4.5776367188e-04,
  2.5987625122e-05,
  7.5437128544e-08,
  6.0026650317e-11,
  7.3896444519e-13,
  5.3845816694e-15,
  5.6378512969e-18,
  8.3009228831e-20,
  3.2756352257e-22,
  6.3331015649e-25,
};
static const float
zero = 0.0,
one = 1.0,
two8 = 2.5600000000e+02,
twon8 = 3.9062500000e-03;
 int func_0898B25C(float *x, float *y, int e0, int nx, int prec, const __int32_t *ipio2)
{
 __int32_t jz,jx,jv,jp,jk,carry,n,iq[20],i,j,k,m,q0,ih;
 float z,fw,f[20],fq[20],q[20];
 jk = init_jk[prec];
 jp = jk;
 jx = nx-1;
 jv = (e0-3)/8; if(jv<0) jv=0;
 q0 = e0-8*(jv+1);
 j = jv-jx; m = jx+jk;
 for(i=0;i<=m;i++,j++) f[i] = (j<0)? zero : (float) ipio2[j];
 for (i=0;i<=jk;i++) {
     for(j=0,fw=0.0;j<=jx;j++) fw += x[j]*f[jx+i-j]; q[i] = fw;
 }
 jz = jk;
recompute:
 for(i=0,j=jz,z=q[jz];j>0;i++,j--) {
     fw = (float)((__int32_t)(twon8* z));
     iq[i] = (__int32_t)(z-two8*fw);
     z = q[j-1]+fw;
 }
 z = func_0898BF58(z,(int)q0);
 z -= (float)8.0*func_0898BE24(z*(float)0.125);
 n = (__int32_t) z;
 z -= (float)n;
 ih = 0;
 if(q0>0) {
     i = (iq[jz-1]>>(8-q0)); n += i;
     iq[jz-1] -= i<<(8-q0);
     ih = iq[jz-1]>>(7-q0);
 }
 else if(q0==0) ih = iq[jz-1]>>8;
 else if(z>=(float)0.5) ih=2;
 if(ih>0) {
     n += 1; carry = 0;
     for(i=0;i<jz ;i++) {
  j = iq[i];
  if(carry==0) {
      if(j!=0) {
   carry = 1; iq[i] = 0x100- j;
      }
  } else iq[i] = 0xff - j;
     }
     if(q0>0) {
         switch(q0) {
         case 1:
         iq[jz-1] &= 0x7f; break;
      case 2:
         iq[jz-1] &= 0x3f; break;
         }
     }
     if(ih==2) {
  z = one - z;
  if(carry!=0) z -= func_0898BF58(one,(int)q0);
     }
 }
 if(z==zero) {
     j = 0;
     for (i=jz-1;i>=jk;i--) j |= iq[i];
     if(j==0) {
  for(k=1;iq[jk-k]==0;k++);
  for(i=jz+1;i<=jz+k;i++) {
      f[jx+i] = (float) ipio2[jv+i];
      for(j=0,fw=0.0;j<=jx;j++) fw += x[j]*f[jx+i-j];
      q[i] = fw;
  }
  jz += k;
  goto recompute;
     }
 }
 if(z==(float)0.0) {
     jz -= 1; q0 -= 8;
     while(iq[jz]==0) { jz--; q0-=8;}
 } else {
     z = func_0898BF58(z,-(int)q0);
     if(z>=two8) {
  fw = (float)((__int32_t)(twon8*z));
  iq[jz] = (__int32_t)(z-two8*fw);
  jz += 1; q0 += 8;
  iq[jz] = (__int32_t) fw;
     } else iq[jz] = (__int32_t) z ;
 }
 fw = func_0898BF58(one,(int)q0);
 for(i=jz;i>=0;i--) {
     q[i] = fw*(float)iq[i]; fw*=twon8;
 }
 for(i=jz;i>=0;i--) {
     for(fw=0.0,k=0;k<=jp&&k<=jz-i;k++) fw += PIo2[k]*q[i+k];
     fq[jz-i] = fw;
 }
 switch(prec) {
     case 0:
  fw = 0.0;
  for (i=jz;i>=0;i--) fw += fq[i];
  y[0] = (ih==0)? fw: -fw;
  break;
     case 1:
     case 2:
  fw = 0.0;
  for (i=jz;i>=0;i--) fw += fq[i];
  y[0] = (ih==0)? fw: -fw;
  fw = fq[0]-fw;
  for (i=1;i<=jz;i++) fw += fq[i];
  y[1] = (ih==0)? fw: -fw;
  break;
     case 3:
  for (i=jz;i>0;i--) {
      fw = fq[i-1]+fq[i];
      fq[i] += fq[i-1]-fw;
      fq[i-1] = fw;
  }
  for (i=jz;i>1;i--) {
      fw = fq[i-1]+fq[i];
      fq[i] += fq[i-1]-fw;
      fq[i-1] = fw;
  }
  for (fw=0.0,i=jz;i>=2;i--) fw += fq[i];
  if(ih==0) {
      y[0] = fq[0]; y[1] = fq[1]; y[2] = fw;
  } else {
      y[0] = -fq[0]; y[1] = -fq[1]; y[2] = -fw;
  }
 }
 return n&7;
}
