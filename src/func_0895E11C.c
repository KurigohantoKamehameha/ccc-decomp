typedef struct Dir { char pad0[0x1804]; char names[64][0x80]; int n; int f3808; } Dir;
typedef struct Obj { char pad0[0x1C0]; char pak[0x40]; } Obj;
void func_0895CAFC(Dir *d);
int func_0895D8AC(int path, Dir *d);
void func_0895CB48(Dir *d, int a);

void Field_MakeSubMapPakName(Obj *o, int path, char *out, int a, int b);
void Path_StripExt(char *a, char *b);
void Pak_Request(char *path, int a, int b, int c, int d);
void *memset(void *p, int c, unsigned int n);
void *memcpy(void *d, const void *s, unsigned int n);
void func_0895E11C(Obj *o, int path, int a, int b)
{
    Dir d;
    char name[0x80];
    func_0895CAFC(&d);
    if (func_0895D8AC(path, &d) != 0 && d.n > 0) {
        Field_MakeSubMapPakName(o, path, name, a, b);
        Path_StripExt(name, name);
        Pak_Request(name, 0, -1, 0, 0);
        memset(o->pak, 0, 0x40);
        memcpy(o->pak, name, 0x40);
    }
    func_0895CB48(&d, 2);
}
