typedef struct {
    char pad[0x2F0];
    char records[12];
    char msg[16];
    int step;
    char gap[0x324 - 0x310];
    int kind;
    char reserved[0x920 - 0x328];
    void *file;
    char gap924[12];
    unsigned char started;
} Screen;

typedef struct { void *data; unsigned int size; } Buffer;
extern Buffer D_08B65518;
extern void *g_Sound;
extern char D_089B8AC0[1], D_089B8AA0[1], D_089B8D1C[1], D_089B8D38[1];
extern char D_089B8C2C[1], D_089B8C4C[1], D_089B8C6C[1], D_089B8C88[1], D_089B8CA8[1];
extern char D_089B8CC8[1], D_089B8CE4[1], D_089B8CFC[1];
char *Osioki_MakeDatPath(Screen *, int);
char *Sg_MakeDatPath(Screen *, int);
char *Osioki_MakeTxbPath(Screen *, int);
char *Sg_MakeTxbPath(Screen *, int);
void func_088054F8(char *, void **, unsigned int *);
void func_0880562C(void *, void *, unsigned int);
void func_089565E8(void *, int, int);
int func_089564A4(void);
void func_0895644C(void);
int LayoutRes_Load(char *path, int id, int mode);
int func_088E5674(char *path, int id);
int TexBank_Load(char *path, int id, int mode);
int func_088B988C(int id);
void Sound_LoadBank(void *s, int id);
void func_089A2B48(void *msg, char *text, int a);
void func_089A2B88(void *msg, int a);
void *File_Load(char *path, int a, unsigned int *size, int b, int c, int d);

void Osioki_LoadAssets(Screen *s)
{
    switch (s->step) {
    case 0:
        D_08B65518.data = 0;
        D_08B65518.size = 0;
        if (!LayoutRes_Load(D_089B8C2C, 0x432, 1) ||
            !LayoutRes_Load(D_089B8C4C, 0x433, 1) ||
            !LayoutRes_Load(D_089B8C6C, 0x434, 1) ||
            !LayoutRes_Load(D_089B8C88, 0x435, 1) ||
            !LayoutRes_Load(D_089B8CA8, 0x437, 1) ||
            !LayoutRes_Load(Osioki_MakeDatPath(s, s->kind), 0x436, 1) ||
            !LayoutRes_Load(Sg_MakeDatPath(s, s->kind), 0x42C, 1) ||
            !func_088E5674(D_089B8CC8, 0x433) ||
            !func_088E5674(D_089B8CE4, 0x42C) ||
            !TexBank_Load(D_089B8CFC, 0x294, 0) ||
            !TexBank_Load(Osioki_MakeTxbPath(s, s->kind), 0x295, 0) ||
            !TexBank_Load(Sg_MakeTxbPath(s, s->kind), 0x265, 0)) {
            func_089A2B48(s->msg, D_089B8AC0, 0);
            break;
        }
        if (!func_088B988C(0x432) || !func_088B988C(0x433) ||
            !func_088B988C(0x434) || !func_088B988C(0x435) ||
            !func_088B988C(0x437) || !func_088B988C(0x436) ||
            !func_088B988C(0x42C)) {
            func_089A2B48(s->msg, D_089B8AC0, 0);
            return;
        }
        func_089A2B88(s->msg, 1);
        break;
    case 1:
        func_088054F8(D_089B8D1C, &D_08B65518.data, &D_08B65518.size);
        func_0880562C(s->records, D_08B65518.data, D_08B65518.size);
        Sound_LoadBank(g_Sound, 14);
        s->file = File_Load(D_089B8D38, 0, 0, -1, 0, 0);
        func_089565E8(s->file, 1, 0);
        if (!func_089564A4()) {
            func_0895644C();
            s->started = 1;
        }
        func_089A2B48(s->msg, D_089B8AA0, 0);
        break;
    }
}
