extern "C" int D_08B6F500;
extern "C" int Crt_Sbrk(int);
struct _reent { int _errno; };
extern "C" int func_08993290(struct _reent *ptr, int a){ int ret; D_08B6F500 = 0; if ((ret = Crt_Sbrk(a)) == -1 && D_08B6F500 != 0) ptr->_errno = D_08B6F500; return ret; }
