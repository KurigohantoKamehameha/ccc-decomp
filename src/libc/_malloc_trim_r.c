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
extern void *func_08993290 (struct _reent *, size_t);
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
void _free_r(struct _reent *reent_ptr, void*);
int _malloc_trim_r(struct _reent *reent_ptr, size_t);
struct malloc_chunk
{
  size_t prev_size;
  size_t size;
  struct malloc_chunk* fd;
  struct malloc_chunk* bk;
};
typedef struct malloc_chunk* mchunkptr;
typedef struct malloc_chunk* mbinptr;
extern mbinptr D_08A2C040[128 * 2 + 2];
extern unsigned long __malloc_trim_threshold;
extern unsigned long __malloc_top_pad;
extern char* D_08A2C450;
extern struct mallinfo D_08A2C45C;
void _free_r(struct _reent *reent_ptr, void* mem)
{
  mchunkptr p;
  size_t hd;
  size_t sz;
  int idx;
  mchunkptr next;
  size_t nextsz;
  size_t prevsz;
  mchunkptr bck;
  mchunkptr fwd;
  int islr;
  if (mem == 0)
    return;
  __malloc_lock(reent_ptr);
  p = ((mchunkptr)((char*)(mem) - 2*(sizeof(size_t))));
  hd = p->size;
  ;
  sz = hd & ~0x1;
  next = ((mchunkptr)(((char*)(p)) + (sz)));
  nextsz = ((next)->size & ~((0x1|0x2)));
  if (next == (((mbinptr)((char*)&(D_08A2C040[2*(0) + 2]) - 2*(sizeof(size_t))))->fd))
  {
    sz += nextsz;
    if (!(hd & 0x1))
    {
      prevsz = p->prev_size;
      p = ((mchunkptr)(((char*)(p)) + (-prevsz)));
      sz += prevsz;
      { bck = p->bk; fwd = p->fd; fwd->bk = bck; bck->fd = fwd; };
    }
    ((p)->size = (sz | 0x1));
    (((mbinptr)((char*)&(D_08A2C040[2*(0) + 2]) - 2*(sizeof(size_t))))->fd) = p;
    if ((unsigned long)(sz) >= (unsigned long)__malloc_trim_threshold)
      _malloc_trim_r(reent_ptr, __malloc_top_pad);
    __malloc_unlock(reent_ptr);
    return;
  }
  ((next)->size = (nextsz));
  islr = 0;
  if (!(hd & 0x1))
  {
    prevsz = p->prev_size;
    p = ((mchunkptr)(((char*)(p)) + (-prevsz)));
    sz += prevsz;
    if (p->fd == (((mbinptr)((char*)&(D_08A2C040[2*(1) + 2]) - 2*(sizeof(size_t))))))
      islr = 1;
    else
      { bck = p->bk; fwd = p->fd; fwd->bk = bck; bck->fd = fwd; };
  }
  if (!((((mchunkptr)(((char*)(next)) + (nextsz)))->size & 0x1)))
  {
    sz += nextsz;
    if (!islr && next->fd == (((mbinptr)((char*)&(D_08A2C040[2*(1) + 2]) - 2*(sizeof(size_t))))))
    {
      islr = 1;
      { (((mbinptr)((char*)&(D_08A2C040[2*(1) + 2]) - 2*(sizeof(size_t)))))->fd = (((mbinptr)((char*)&(D_08A2C040[2*(1) + 2]) - 2*(sizeof(size_t)))))->bk = p; p->fd = p->bk = (((mbinptr)((char*)&(D_08A2C040[2*(1) + 2]) - 2*(sizeof(size_t))))); };
    }
    else
      { bck = next->bk; fwd = next->fd; fwd->bk = bck; bck->fd = fwd; };
  }
  ((p)->size = (sz | 0x1));
  (((mchunkptr)((char*)(p) + (sz)))->prev_size = (sz));
  if (!islr)
    { if (sz < 512) { idx = (((unsigned long)(sz)) >> 3); ((((mbinptr)((char*)&(D_08A2C040[2*(0) + 2]) - 2*(sizeof(size_t))))->size) |= ((unsigned long)1 << (idx / 4))); bck = ((mbinptr)((char*)&(D_08A2C040[2*(idx) + 2]) - 2*(sizeof(size_t)))); fwd = bck->fd; p->bk = bck; p->fd = fwd; fwd->bk = bck->fd = p; } else { idx = (((((unsigned long)(sz)) >> 9) == 0) ? (((unsigned long)(sz)) >> 3): ((((unsigned long)(sz)) >> 9) <= 4) ? 56 + (((unsigned long)(sz)) >> 6): ((((unsigned long)(sz)) >> 9) <= 20) ? 91 + (((unsigned long)(sz)) >> 9): ((((unsigned long)(sz)) >> 9) <= 84) ? 110 + (((unsigned long)(sz)) >> 12): ((((unsigned long)(sz)) >> 9) <= 340) ? 119 + (((unsigned long)(sz)) >> 15): ((((unsigned long)(sz)) >> 9) <= 1364) ? 124 + (((unsigned long)(sz)) >> 18): 126); bck = ((mbinptr)((char*)&(D_08A2C040[2*(idx) + 2]) - 2*(sizeof(size_t)))); fwd = bck->fd; if (fwd == bck) ((((mbinptr)((char*)&(D_08A2C040[2*(0) + 2]) - 2*(sizeof(size_t))))->size) |= ((unsigned long)1 << (idx / 4))); else { while (fwd != bck && sz < ((fwd)->size & ~((0x1|0x2)))) fwd = fwd->fd; bck = fwd->bk; } p->bk = bck; p->fd = fwd; fwd->bk = bck->fd = p; } };
  __malloc_unlock(reent_ptr);
}
int _malloc_trim_r(struct _reent *reent_ptr, size_t pad)
{
  long top_size;
  long extra;
  char* current_brk;
  char* new_brk;
  unsigned long pagesz = (4096);
  __malloc_lock(reent_ptr);
  top_size = (((((mbinptr)((char*)&(D_08A2C040[2*(0) + 2]) - 2*(sizeof(size_t))))->fd))->size & ~((0x1|0x2)));
  extra = ((top_size - pad - (sizeof(struct malloc_chunk)) + (pagesz-1)) / pagesz - 1) * pagesz;
  if (extra < (long)pagesz)
  {
    __malloc_unlock(reent_ptr);
    return 0;
  }
  else
  {
    current_brk = (char*)(func_08993290(reent_ptr, (0)));
    if (current_brk != (char*)((((mbinptr)((char*)&(D_08A2C040[2*(0) + 2]) - 2*(sizeof(size_t))))->fd)) + top_size)
    {
      __malloc_unlock(reent_ptr);
      return 0;
    }
    else
    {
      new_brk = (char*)(func_08993290(reent_ptr, (-extra)));
      if (new_brk == (char*)(-1))
      {
        current_brk = (char*)(func_08993290(reent_ptr, (0)));
        top_size = current_brk - (char*)(((mbinptr)((char*)&(D_08A2C040[2*(0) + 2]) - 2*(sizeof(size_t))))->fd);
        if (top_size >= (long)(sizeof(struct malloc_chunk)))
        {
          (D_08A2C45C.arena) = current_brk - D_08A2C450;
          (((((mbinptr)((char*)&(D_08A2C040[2*(0) + 2]) - 2*(sizeof(size_t))))->fd))->size = (top_size | 0x1));
        }
        ;
 __malloc_unlock(reent_ptr);
        return 0;
      }
      else
      {
        (((((mbinptr)((char*)&(D_08A2C040[2*(0) + 2]) - 2*(sizeof(size_t))))->fd))->size = ((top_size - extra) | 0x1));
        (D_08A2C45C.arena) -= extra;
        ;
 __malloc_unlock(reent_ptr);
        return 1;
      }
    }
  }
}
