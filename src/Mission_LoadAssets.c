typedef struct { void *a, *b; } Assets;
typedef struct { char pad[0xB0]; char request[0x10]; int pending; } State;
extern Assets D_08B654E0;
extern const char D_089B7D40[1], D_089B7D60[1], D_089B7D84[1], D_089B7D30[1], D_089B7D20[1];
extern int LayoutRes_Load(const char *, int, int);
extern int func_088E5674(const char *, int);
extern int TexBank_Load(const char *, int, void *);
extern void func_089A1A74(void *, const char *, void *);
void Mission_LoadAssets(State *s)
{
    Assets *assets;
    char *request;
    if (s->pending)
        return;
    assets = &D_08B654E0;
    D_08B654E0.a = 0;
    assets->b = 0;

    int loaded = LayoutRes_Load(D_089B7D40, 0x43E, 1);
    request = s->request;
    if (loaded) {
        if (!func_088E5674(D_089B7D60, 0x43E))
            goto fail;
        if (!TexBank_Load(D_089B7D84, 0x272, 0))
            goto fail;
        goto success;
    }
fail:
    func_089A1A74(request, D_089B7D30, 0);
    goto done;
success:
    func_089A1A74(request, D_089B7D20, 0);
done:
    return;
}
