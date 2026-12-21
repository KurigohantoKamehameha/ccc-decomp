struct Row { int a, b, c; };
struct S { int ar; Row *rows; };
struct Dir { int v[8]; Dir(); ~Dir(); };
struct Entry { int a; char name[0x7C]; Entry(); ~Entry(); };
extern "C" {
extern const char D_089A84FC[1];
void func_088E1338(void *);
int func_088E13F8(int, void *);
void func_088E1368(void *, int);
void func_088E1394(void *);
int func_088E1450(int, void *, int);
void func_088E13CC(void *, int);
int func_0880F94C(S *);
char *func_0880F954(char *, int);
int sprintf(char *, const char *, ...);
void *memset(void *, int, unsigned int);
int strncmp(const char *, const char *, unsigned int);
}
inline Dir::Dir() { func_088E1338(this); }
inline Dir::~Dir() { func_088E1368(this, 2); }
inline Entry::Entry() { func_088E1394(this); }
inline Entry::~Entry() { func_088E13CC(this, 2); }
extern "C" Row *func_0880F794(S *s, int id)
{
    if (!s->ar)
        return 0;
    Dir st;
    if (!func_088E13F8(s->ar, &st))
        return 0;
    char name[8];
    memset(name, 0, 8);
    sprintf(name, D_089A84FC, id);
    int n = func_0880F94C(s);
    for (int i = 0; i < n; i++) {
        Entry e;
        if (func_088E1450(s->ar, &e, i)) {
            char *p = func_0880F954(e.name, '/');
            if (p && !strncmp(name, p + 1, 4))
                return &s->rows[i];
        }
    }
    return 0;
}
