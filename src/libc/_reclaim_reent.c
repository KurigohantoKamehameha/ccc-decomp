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
extern struct _reent *D_08A2BCA4 ;
void _reclaim_reent (struct _reent *);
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
void _free_r (struct _reent *, void *);
struct stat;
struct tms;
struct timeval;
struct timezone;
void
cleanup_glue (ptr, glue)
     struct _reent *ptr;
     struct _glue *glue;
{
  if (glue->_next)
    cleanup_glue (ptr, glue->_next);
  _free_r (ptr, glue);
}
void
_reclaim_reent (ptr)
     struct _reent *ptr;
{
  if (ptr != D_08A2BCA4)
    {
      if (ptr->_freelist)
 {
   int i;
   for (i = 0; i < 15 ; i++)
     {
       struct _Bigint *thisone, *nextone;
       nextone = ptr->_freelist[i];
       while (nextone)
  {
    thisone = nextone;
    nextone = nextone->_next;
    _free_r (ptr, thisone);
  }
     }
   _free_r (ptr, ptr->_freelist);
 }
      if ((ptr->_atexit) && (ptr->_atexit != &ptr->_atexit0))
 {
   struct _atexit *p, *q;
   for (p = ptr->_atexit; p != &ptr->_atexit0;)
     {
       q = p;
       p = p->_next;
       _free_r (ptr, q);
     }
 }
      if (ptr->_cvtbuf)
 _free_r (ptr, ptr->_cvtbuf);
      if (ptr->__sdidinit)
 {
   ptr->__cleanup (ptr);
   if (ptr->__sglue._next)
     cleanup_glue (ptr, ptr->__sglue._next);
 }
    }
}
void
_wrapup_reent(struct _reent *ptr)
{
  register struct _atexit *p;
  register int n;
  if (ptr == 0)
      ptr = D_08A2BCA4;
  for (p = ptr->_atexit; p; p = p->_next)
    for (n = p->_ind; --n >= 0;)
      (*p->_fns[n]) ();
  if (ptr->__cleanup)
    (*ptr->__cleanup) (ptr);
}
