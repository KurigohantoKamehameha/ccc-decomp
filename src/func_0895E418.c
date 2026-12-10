typedef struct Dir { char pad0[0x1804]; char names[64][0x80]; int n; int f3808; } Dir;
typedef struct Obj { char pad0[0x1C0]; char pak[0x40]; } Obj;
void func_0895CAFC(Dir *d);
int func_0895D8AC(int path, Dir *d);
void func_0895CB48(Dir *d, int a);

extern char D_08A1FE24[1], D_08A1FE34[1], D_08A1FE48[1], D_08A1FE4C[1], D_08A1FE54[1];
char *func_088E1BEC(char *name);
char *strstr(const char *s, const char *t);
int strcmp(const char *a, const char *b);
int func_08872770(char *name);
int func_08872A98(char *name);
void TexBank_Free(int id);
int Actor_FindByName(char *name);
void func_0895E418(int *path)
{
    Dir d;
    int i;
    func_0895CAFC(&d);
    if (func_0895D8AC(*path, &d) != 0 && d.n > 0) {
        for (i = 0; i < d.n; i++) {
            char *name = d.names[i];
            char *ext = func_088E1BEC(name);
            int id;
            if (strcmp(ext, D_08A1FE48) == 0) {
                Actor_FindByName(D_08A1FE4C);
            } else if (strcmp(ext, D_08A1FE54) == 0 && strstr(name, D_08A1FE24) != 0) {
                id = func_08872770(name);
                if (id >= 0)
                    TexBank_Free(id);
            } else if (strcmp(ext, D_08A1FE54) == 0 && strstr(name, D_08A1FE34) != 0) {
                id = func_08872A98(name);
                if (id >= 0)
                    TexBank_Free(id);
            }
        }
    }
    func_0895CB48(&d, 2);
}
