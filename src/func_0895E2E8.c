typedef struct Dir { char pad0[0x1804]; char names[64][0x80]; int n; int f3808; } Dir;
extern char D_08A1FE24[1], D_08A1FE34[1];
void func_0895CAFC(Dir *d);
int func_0895D8AC(int path, Dir *d);
void func_0895CB48(Dir *d, int a);
char *func_088E1BEC(char *name);
char *strstr(const char *s, const char *t);
int func_08872770(char *name);
int func_08872A98(char *name);
int TexBank_Load(char *path, int id, int mode);
void func_0895E2E8(int a, int path)
{
    Dir d;
    int i;
    func_0895CAFC(&d);
    if (func_0895D8AC(path, &d) != 0 && d.n > 0) {
        for (i = 0; i < d.n; i++) {
            char *name = d.names[i];
            char *ext = func_088E1BEC(name);
            int id;
            if (strstr(name, D_08A1FE24) != 0) {
                id = func_08872770(name);
                if (id >= 0)
                    TexBank_Load(name, id, 0);
            } else if (strstr(ext, D_08A1FE34) == 0) {
                id = func_08872A98(name);
                if (id >= 0)
                    TexBank_Load(name, id, 0);
            }
        }
    }
    func_0895CB48(&d, 2);
}
