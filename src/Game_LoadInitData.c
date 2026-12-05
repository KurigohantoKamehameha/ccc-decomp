typedef struct { char pad[0x40]; int persistent; } Save;
typedef struct {
    void *persistent, *save, *state;
    char pad0C[0x10]; int f1C; char gap20[0x70]; int f90; unsigned char f94;
} Init;
extern Init D_08B5D290;
extern Save g_Save;
extern char g_GameState[1];
extern const char D_089A7AD8[1];
extern void *D_08B64370;
extern void func_0880701C(void), func_08806F50(void), func_08807D94(void);
extern void func_0893A310(void (*)(void));
extern void *File_Load(const char *, void *, void *, int, void *, void *);
extern void Field_LoadLists(void), Field_LoadParamList(void), func_08833154(void), func_08820B3C(void);
extern void ParamTables_Load(void), MainMenu_LoadAssets(void), func_08894244(void), func_08873B6C(void), func_088E161C(void);
void Game_LoadInitData(void)
{
    Init *init;
    Save *save;
    func_0880701C();
    func_08806F50();
    init = &D_08B5D290;
    save = &g_Save;
    init->f94 = 0;
    int *persistent = &save->persistent;
    init->save = save;
    D_08B5D290.persistent = persistent;
    init->state = g_GameState;
    init->f1C = 0;
    init->f90 = -1;
    func_0893A310(func_08807D94);
    D_08B64370 = File_Load(D_089A7AD8, 0, 0, -1, 0, 0);
    Field_LoadLists();
    Field_LoadParamList();
    func_08833154();
    func_08820B3C();
    ParamTables_Load();
    MainMenu_LoadAssets();
    func_08894244();
    func_08873B6C();
    func_088E161C();
}
