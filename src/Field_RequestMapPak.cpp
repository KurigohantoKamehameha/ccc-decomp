extern "C" char D_08A1FDF0[1];
extern "C" int sprintf(char *, const char *, ...);
extern "C" void Pak_Request(char *, int, int, int, int);
extern "C" void Field_RequestMapPak(void *t, int a){ char buf[0x100]; sprintf(buf, D_08A1FDF0, a); Pak_Request(buf, 0, -1, 0, 0); }
