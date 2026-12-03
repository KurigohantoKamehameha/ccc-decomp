extern "C" {
extern const char _ctype_[];
#define _U 01
#define isupper(c) ((_ctype_ + 1)[(int)(c)] & _U)
static __inline int tolower(int c) { if (isupper(c)) return c + 32; return c; }
int strcasecmp(const char *s1, const char *s2)
{
    while (*s1 != '\0' && tolower(*s1) == tolower(*s2)) {
        s1++;
        s2++;
    }
    return tolower(*(unsigned char *)s1) - tolower(*(unsigned char *)s2);
}

}
