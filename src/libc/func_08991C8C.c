/* 0x08991C8C — matches SNC 1.2.7503.0 -O2. */
typedef unsigned int size_t;
typedef int ptrdiff_t;
typedef int wchar_t;
typedef int __int32_t;
typedef unsigned int __uint32_t;
typedef char *va_list;
typedef char *__gnuc_va_list;
typedef unsigned char u_char;
typedef unsigned short u_short;
typedef unsigned int u_int;
typedef unsigned long u_long;
typedef unsigned short ushort;
typedef unsigned int uint;
typedef unsigned long clock_t;
typedef long time_t;
struct timespec {
  time_t tv_sec;
  long tv_nsec;
};
struct itimerspec {
  struct timespec it_interval;
  struct timespec it_value;
};
typedef long daddr_t;
typedef char * caddr_t;
typedef unsigned short ino_t;
typedef short dev_t;
typedef long off_t;
typedef unsigned short uid_t;
typedef unsigned short gid_t;
typedef int pid_t;
typedef long key_t;
typedef long ssize_t;
typedef unsigned int mode_t ;
typedef unsigned short nlink_t;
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
clock_t clock (void);
double difftime (time_t _time2, time_t _time1);
time_t mktime (struct tm *_timeptr);
time_t time (time_t *_timer);
char *asctime (const struct tm *_tblock);
char *ctime (const time_t *_time);
struct tm *gmtime (const time_t *_timer);
struct tm *localtime (const time_t *_timer);
size_t strftime (char *_s, size_t _maxsize, const char *_fmt, const struct tm *_t);
char *asctime_r (const struct tm *, char *);
char *ctime_r (const time_t *, char *);
struct tm *gmtime_r (const time_t *, struct tm *);
struct tm *localtime_r (const time_t *, struct tm *);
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
void _reclaim_reent (struct _reent *);
typedef _fpos_t fpos_t;
typedef struct __sFILE FILE;
int remove (const char *);
int rename (const char *, const char *);
char * tempnam (const char *, const char *);
FILE * tmpfile (void);
char * tmpnam (char *);
int fclose (FILE *);
int fflush (FILE *);
FILE * freopen (const char *, const char *, FILE *);
void setbuf (FILE *, char *);
int setvbuf (FILE *, char *, int, size_t);
int fprintf (FILE *, const char *, ...);
int fscanf (FILE *, const char *, ...);
int printf (const char *, ...);
int scanf (const char *, ...);
int sscanf (const char *, const char *, ...);
int vfprintf (FILE *, const char *, char*);
int vprintf (const char *, char*);
int vsprintf (char *, const char *, char*);
int vsnprintf (char *, size_t, const char *, char*);
int fgetc (FILE *);
char * fgets (char *, int, FILE *);
int fputc (int, FILE *);
int fputs (const char *, FILE *);
int getc (FILE *);
int getchar (void);
char * gets (char *);
int putc (int, FILE *);
int putchar (int);
int puts (const char *);
int ungetc (int, FILE *);
size_t fread (void *, size_t _size, size_t _n, FILE *);
size_t fwrite (const void * , size_t _size, size_t _n, FILE *);
int fgetpos (FILE *, fpos_t *);
int fseek (FILE *, long, int);
int fsetpos (FILE *, const fpos_t *);
long ftell ( FILE *);
void rewind (FILE *);
void clearerr (FILE *);
int feof (FILE *);
int ferror (FILE *);
void perror (const char *);
FILE * fopen (const char *_name, const char *_type);
int sprintf (char *, const char *, ...);
int snprintf (char *, size_t, const char *, ...);
int vfiprintf (FILE *, const char *, char*);
int iprintf (const char *, ...);
int fiprintf (FILE *, const char *, ...);
int siprintf (char *, const char *, ...);
FILE * fdopen (int, const char *);
int fileno (FILE *);
int getw (FILE *);
int pclose (FILE *);
FILE * popen (const char *, const char *);
int putw (int, FILE *);
void setbuffer (FILE *, char *, int);
int setlinebuf (FILE *);
FILE * _fdopen_r (struct _reent *, int, const char *);
FILE * _fopen_r (struct _reent *, const char *, const char *);
int _getchar_r (struct _reent *);
char * _gets_r (struct _reent *, char *);
int _iprintf_r (struct _reent *, const char *, ...);
int _mkstemp_r (struct _reent *, char *);
char * _mktemp_r (struct _reent *, char *);
void _perror_r (struct _reent *, const char *);
int _printf_r (struct _reent *, const char *, ...);
int _putchar_r (struct _reent *, int);
int _puts_r (struct _reent *, const char *);
int _remove_r (struct _reent *, const char *);
int _rename_r (struct _reent *, const char *_old, const char *_new);
int _scanf_r (struct _reent *, const char *, ...);
int _sprintf_r (struct _reent *, char *, const char *, ...);
int _snprintf_r (struct _reent *, char *, size_t, const char *, ...);
char * _tempnam_r (struct _reent *, const char *, const char *);
FILE * _tmpfile_r (struct _reent *);
char * _tmpnam_r (struct _reent *, char *);
int _vfprintf_r (struct _reent *, FILE *, const char *, char*);
int _vprintf_r (struct _reent *, const char *, char*);
int _vsprintf_r (struct _reent *, char *, const char *, char*);
int _vsnprintf_r (struct _reent *, char *, size_t, const char *, char*);
int __srget (FILE *);
int __swbuf (int, FILE *);
FILE *funopen (const void * _cookie, int (*readfn)(void * _cookie, char *_buf, int _n), int (*writefn)(void * _cookie, const char *_buf, int _n), fpos_t (*seekfn)(void * _cookie, fpos_t _off, int _whence), int (*closefn)(void * _cookie));
typedef long _off_t;
typedef long _ssize_t;
struct stat;
struct tms;
struct timeval;
struct timezone;
extern int _close_r (struct _reent *, int);
extern int _execve_r (struct _reent *, char *, char **, char **);
extern int _fcntl_r (struct _reent *, int, int, int);
extern int _fork_r (struct _reent *);
extern int _fstat_r (struct _reent *, int, struct stat *);
extern int _getpid_r (struct _reent *);
extern int _kill_r (struct _reent *, int, int);
extern int _link_r (struct _reent *, const char *, const char *);
extern _off_t _lseek_r (struct _reent *, int, _off_t, int);
extern int _open_r (struct _reent *, const char *, int, int);
extern _ssize_t _read_r (struct _reent *, int, void *, size_t);
extern void *func_08993290 (struct _reent *, size_t);
extern int _stat_r (struct _reent *, const char *, struct stat *);
extern unsigned long _times_r (struct _reent *, struct tms *);
extern int _unlink_r (struct _reent *, const char *);
extern int _wait_r (struct _reent *, int *);
extern _ssize_t _write_r (struct _reent *, int, const void *, size_t);
extern int _gettimeofday_r (struct _reent *, struct timeval *tp, struct timezone *tzp);
extern void __malloc_lock(struct _reent *);
extern void __malloc_unlock(struct _reent *);
void* memset(void*, int, size_t);
void* memcpy(void*, const void*, size_t);
extern char **environ;
void _exit (int __status ) ;
int access (const char *__path, int __amode );
unsigned alarm (unsigned __secs );
int chdir (const char *__path );
int chmod (const char *__path, mode_t __mode );
int chown (const char *__path, uid_t __owner, gid_t __group );
int close (int __fildes );
char *ctermid (char *__s );
char *cuserid (char *__s );
int dup (int __fildes );
int dup2 (int __fildes, int __fildes2 );
int execl (const char *__path, const char *, ... );
int execle (const char *__path, const char *, ... );
int execlp (const char *__file, const char *, ... );
int execv (const char *__path, char * const __argv[] );
int execve (const char *__path, char * const __argv[], char * const __envp[] );
int execvp (const char *__file, char * const __argv[] );
int fchmod (int __fildes, mode_t __mode );
int fchown (int __fildes, uid_t __owner, gid_t __group );
pid_t fork (void );
long fpathconf (int __fd, int __name );
int fsync (int __fd);
char *getcwd (char *__buf, size_t __size );
gid_t getegid (void );
uid_t geteuid (void );
gid_t getgid (void );
int getgroups (int __gidsetsize, gid_t __grouplist[] );
char *getlogin (void );
char *getpass (__const char *__prompt);
size_t getpagesize (void);
pid_t getpgrp (void );
pid_t getpid (void );
pid_t getppid (void );
uid_t getuid (void );
int isatty (int __fildes );
int lchown (const char *__path, uid_t __owner, gid_t __group );
int link (const char *__path1, const char *__path2 );
int nice (int __nice_value );
off_t lseek (int __fildes, off_t __offset, int __whence );
long pathconf (const char *__path, int __name );
int pause (void );
int pipe (int __fildes[2] );
int read (int __fildes, void *__buf, size_t __nbyte );
int rmdir (const char *__path );
void * sbrk (size_t __incr);
int setgid (gid_t __gid );
int setpgid (pid_t __pid, pid_t __pgid );
pid_t setsid (void );
int setuid (uid_t __uid );
unsigned sleep (unsigned int __seconds );
void swab (const void *, void *, ssize_t);
long sysconf (int __name );
pid_t tcgetpgrp (int __fildes );
int tcsetpgrp (int __fildes, pid_t __pgrp_id );
char *ttyname (int __fildes );
int unlink (const char *__path );
int write (int __fildes, const void *__buf, size_t __nbyte );
pid_t vfork (void );
int _close (int __fildes );
pid_t _fork (void );
pid_t _getpid (void );
int _link (const char *__path1, const char *__path2 );
off_t _lseek (int __fildes, off_t __offset, int __whence );
int _read (int __fildes, void *__buf, size_t __nbyte );
void * _sbrk (size_t __incr);
int _unlink (const char *__path );
int _write (int __fildes, const void *__buf, size_t __nbyte );
int _execve (const char *__path, char * const __argv[], char * const __envp[] );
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
void* _realloc_r(struct _reent *reent_ptr, void*, size_t);
void* _memalign_r(struct _reent *reent_ptr, size_t, size_t);
void* _valloc_r(struct _reent *reent_ptr, size_t);
void* _pvalloc_r(struct _reent *reent_ptr, size_t);
void* _calloc_r(struct _reent *reent_ptr, size_t, size_t);
void cfree(void*);
int func_08991C8C(struct _reent *reent_ptr, size_t);
size_t _malloc_usable_size_r(struct _reent *reent_ptr, void*);
void _malloc_stats_r(struct _reent *reent_ptr);
int _mallopt_r(struct _reent *reent_ptr, int, int);
struct mallinfo _mallinfo_r(struct _reent *reent_ptr);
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
extern unsigned long __malloc_max_sbrked_mem;
extern unsigned long __malloc_max_total_mem;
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
      func_08991C8C(reent_ptr, __malloc_top_pad);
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
int func_08991C8C(struct _reent *reent_ptr, size_t pad)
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
extern void __malloc_update_mallinfo(void);

