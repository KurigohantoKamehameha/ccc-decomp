struct S { char pad[0x78]; int x; };
extern "C" char s_fmt_d_2[1];
extern "C" int sprintf(char *, const char *, ...);
extern "C" void Number_CountDigits(int a)
{
    char buf[32];
    sprintf(buf, s_fmt_d_2, a);
}
