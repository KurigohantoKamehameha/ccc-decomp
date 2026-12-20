extern "C" {

extern char *D_08A29214[1];
extern char D_089BB858[1];
int sprintf(char *, const char *, ...);
void Pak_Request(char *, int, int, int, int);
void Tutorial_RequestPack(int i){ char buf[256]; sprintf(buf, D_089BB858, D_08A29214[i]); Pak_Request(buf, 0x400, -1, 0, 0); }

}
