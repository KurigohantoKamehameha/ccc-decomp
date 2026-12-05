typedef struct { void *left, *right; } Assets;
extern Assets D_08B64FF0;
extern const char D_089B7148[1], D_089B7168[1], D_089B7188[1], D_089B71A8[1];
extern int LayoutRes_Load(const char *, int, int);
extern void func_088B988C(int);
extern int func_088E5674(const char *, int);
extern int TexBank_Load(const char *, int, void *);
extern int func_088054F8(const char *, void **, void **);
unsigned char InfoMatPop_LoadAssets(void)
{
    Assets *assets = &D_08B64FF0;
    D_08B64FF0.left = 0;
    assets->right = 0;
    if (!LayoutRes_Load(D_089B7148, 0x412, 1))
        return 0;
    func_088B988C(0x412);
    if (!func_088E5674(D_089B7168, 0x412))
        return 0;
    if (!TexBank_Load(D_089B7188, 0x139, 0))
        return 0;
    int loaded = func_088054F8(D_089B71A8, &assets->left, &assets->right);
    if (loaded != 0)
        goto success;
    return 0;
success:
    return 1;
}
