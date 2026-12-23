struct S { char pad[0x78]; int x; };
extern "C" char D_089B8624[1];
extern "C" int sprintf(char *, const char *, ...);
extern "C" void Number_CountDigits(int a){ char buf[32]; sprintf(buf, D_089B8624, a);  }
