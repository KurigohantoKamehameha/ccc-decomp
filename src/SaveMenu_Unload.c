typedef struct { int a, b; unsigned char c, d; } Request;
typedef struct { char pad[0x50]; char layout[0x60]; char extra[0x9C]; char job[0x14]; int a,b; char gap168[0x138]; int mode; char gap2A4[0x15]; unsigned char enabled; } State;
extern char D_08B65530[1];
extern const char D_089B8ED0[1];
extern void func_089686DC(void *);
extern void GameState_Set(void *);
extern void func_089A2E18(void *, Request *);
extern void func_0888CE4C(void *);
extern void Layout_Release(void *);
extern void FileRef_Free(void *);
extern void TexBank_Free(int);
extern void ResTable_Remove(int);
extern void LayoutRes_Unload(int);
extern void func_089A2DD0(void *, const char *, void *);
void SaveMenu_Unload(State *s)
{
    Request request;
    void *job;
    if (s->mode == 4) {
        func_089686DC(0);
        if (s->enabled == 1)
            GameState_Set(0);
    }
    request.a = s->a;
    request.b = s->b;
    request.c = 0;
    request.d = 0;
    job = s->job;
    func_089A2E18(job, &request);
    func_0888CE4C(s->extra);
    Layout_Release(s->layout);
    FileRef_Free(D_08B65530);
    TexBank_Free(0x133);
    ResTable_Remove(0x405);
    LayoutRes_Unload(0x405);
    func_089A2DD0(job, D_089B8ED0, 0);
}
