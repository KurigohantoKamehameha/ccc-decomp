extern "C" void memset(void *, int, int);
extern "C" int sprintf(char *, const char *, ...);
extern "C" void Pak_ReleaseByName(char *);
extern "C" void Pak_Release(char *);
extern "C" char D_08A1FBF0[1]; extern "C" char D_08B6CA30[1];
extern "C" void func_08959360(void){ char buf[0x100]; memset(buf, 0, 0xFF); sprintf(buf, D_08A1FBF0, D_08B6CA30); Pak_ReleaseByName(buf); Pak_Release(buf); }
