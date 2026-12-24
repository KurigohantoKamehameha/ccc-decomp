#include "game/vec.h"

#include "game/script_state.h"
#include "game/actor.h"
#include "game/script.h"
#include "game/save.h"
struct Actor;
struct Node { Actor *a; Node *next; int f8; };
struct Group { char p[0x910]; Node head; Node tail; char q[0x12E8]; };
struct Mat { Vec4A x, y, z, w; };

struct Shp { int flags; };
struct Eq { int texture, row, start, backwards, count; float speed; };
struct ScriptS;

extern "C" {
extern Group g_ActorMgr[4]; extern char g_CharaNames[1][5]; extern char *g_ArrayHeaderSize; extern char g_CommonModelA[1], g_CommonModelB[1];
extern const char s_chr_s_0000_ex_dat[1];
extern const char s_chr_s_0000_dat[1];
extern const char s_chr_s_04d_1d_1d_psp_ex_Im[1];
extern const char s_chr_s_04d_1d_1d_psp_Im[1];
extern const char s_chr_s_04d_psp_Im[1];
extern const char s_chr_s_0002_d_ex_mob[1];
extern const char s_chr_s_0002_d_mob[1];
extern const char s_chr_s_0002_mob[1];
extern const char s_chr_s_0005_d_mob[1];
extern const char s_chr_s_0005_mob[1];
extern const char s_chr_s_obj_ex_dat[1];
extern const char s_chr_s_obj_dat[1];
extern const char s_chr_s_0004_tab[1];
extern const char s_shadowShape[1];
extern const char s_peafowl_bShape[1];
extern const char s_chr_s_0000_d_fcb[1];
extern const char s_chr_s_0000_fcb[1];
extern const char s_chr_s_0002_d_txb[1];
extern const char s_chr_s_0002_txb[1];
extern const char s_chr_s_0003_d_txb[1];
extern const char s_chr_s_0003_txb[1];
extern const char s_chr_s_0010_d_txb[1];
extern const char s_chr_s_0010_txb[1];
extern const char s_chr_s_0011_d_txb[1];
extern const char s_chr_s_0011_txb[1];
Actor *Chara_LoadData(int, int, int, int, int); void *Heap3_NewTagged(int, int); void Actor_Ctor(Actor *); void *Mem_New(int); void DList_InsertAfter(Node *, Node *);
void Actor_SetDrawDistance(Actor *, float); void *memset(void *, int, unsigned); void *memcpy(void *, const void *, unsigned); int sprintf(char *, const char *, ...); void CharaData_GetScript(Actor *, void *, char *);
int Heap3_NewArrayTagged(char *, int); Script *func_0898854C(void *, int, int, Script *(*)(Script *), int); Script *__vec_new(void *, int, int, Script *(*)(Script *)); int Area_GetFloor(int);
void Actor_ResetAiScript(Actor *, int); void Chara_InitParams(Actor *, int, int, int); void Chara_InitMp(Actor *); int CharaData_GetModelFlags(ActorSettings *, int); void Chara_LoadModelFiles(Actor *, int, int, int, unsigned char);
void CharaData_GetModel(Actor *, ActorModel *, char *, int); void Model_SetScale(ActorModel *, float); void Actor_SetScale(Actor *, float); void Model_SetFlags(ActorModel *, int); Shp *MotionSet_New(ActorModel *, int, int);
void CharaData_GetMotionPak(Actor *, int, int *, char *, int, int); void MotionSet_SetPak(Shp *, int, int); int CommonUi_GetMotionPak(int); int func_0896B21C(void); void FieldObj_LoadScript(char *, int); void CharaData_GetUvAnimPak(Actor *, int *, char *, int);
void MotionSet_SetUvAnims(Shp *, int); int Chara_LoadTextures(int, int, int, ActorModel *, int); int Shadow_Create(ActorModel *); void Vfpu_Mat4Identity(Mat *); void Model_Update(ActorModel *); void Actor_ClearButtons(Actor *); void Actor_CreateLookPose(Actor *, Actor *);
int func_08821E40(int); void Actor_InitLookAt(Actor *); int LookAtNpc_HasParams(int); void Actor_InitLookAtNpc(Actor *, int); void Actor_SetHands(Actor *, int, int, int); void Model_ShowMesh(ActorModel *, const char *, int); void Actor_ShowWeapon(Actor *, int, int);
void Actor_ShowGlasses(Actor *, int); void Actor_SelectFace(Actor *, int); void Actor_SetBlinkMode(Actor *, int); void Model_GetWorldMatrixById(ActorModel *, int, Mat *); void Actor_ShowCheek(Actor *, int); void Actor_SelectAnkle(Actor *, int); int func_0896B0EC(void); void Model_SetBaseModel(ActorModel *, void *);
int Model_GetTexture(ActorModel *, int); void PaletteAnim_SetParams(ActorSlot *, unsigned char, unsigned char, unsigned char, unsigned char, float); void PaletteAnim_SetTexture(ActorSlot *, int); void func_0881F7B8(Actor *); char *Chara_GetSlot(int); int File_Load(const char *, int, int, int, int, int);
void CharaAnimPaks_Load(void *, int, int); void Chara_SetMaterialAnimById(void); void ActorCallback_Set(void *, Actor *, void (*)(void)); void ActorTextures_Load(void *, char *); void Chara_LoadDungeonIcon(int, int, bool, int); void Actor_InitCostume(Actor *, int, int, int, int, short, short, short, short); void Actor_AttachDefaultEffect(Actor *, int, int);
}
inline void *operator new(unsigned n) { return Mem_New(n); }
inline void *operator new(unsigned n, int k) { return Heap3_NewTagged(n, k); }
struct ActorC : Actor { ActorC() { Actor_Ctor(this); } };
inline Script *Scripts(int n) { Script *s = 0; int k = n; int off = Heap3_NewArrayTagged(g_ArrayHeaderSize + 0x1C0, 1); if (off) s = func_0898854C((char *)(off + (int)g_ArrayHeaderSize), k, 0xE0, Script_Init, 0); return s; }
extern "C" Actor *Chara_LoadModel(int side, int kind, int id, int slot, int charaId, bool player, int arg6, int arg7, int arg8, int num, int variant, bool quiet, bool force, bool alt, bool async)
{
    int mode = 0, flags = 0;
    GameState *gs = &g_GameState;
    char path[0x40];
    char *pp = path;
    Eq *tab[4];
    const char *name = g_CharaNames[id];
    if (alt)
    {
        flags = 2;
        mode = 0x1000;
    }
    Actor *data = Chara_LoadData(id, mode, num, variant, async);
    Actor *a;
    if (async)
        a = new (1) ActorC;
    else
        a = new ActorC;
    if (a)
        a->async = async;
    if (player)
    {
        DList_InsertAfter(&g_ActorMgr[side].head, ((Node *)&a->node));
        DList_InsertAfter(&g_ActorMgr[side].tail, ((Node *)&a->link));
        a->owner = &g_ActorMgr[side];
    }
    a->id = id;
    a->kind = kind;
    a->scriptSlot = kind;
    a->group = side;
    a->flags = 0;
    a->assetFlags = 0;
    a->linkId = slot;
    a->assetFlags |= flags;
    if ((*(int *)&g_GameState.flags) & 0x40)
        Actor_SetDrawDistance(a, 23.0f);
    else
        Actor_SetDrawDistance(a, 16.0f);
    memset(a->name, 0, 0x10);
    if (a->assetFlags & 2)
        sprintf(path, s_chr_s_0000_ex_dat, name);
    else
        sprintf(path, s_chr_s_0000_dat, name);
    CharaData_GetScript(data, ((char *)&a->script), path);
    a->script.subCount = 2;
    if (async)
    {
        a->script.subs = Scripts(a->script.subCount);
    }
    else
        a->script.subs = __vec_new(0, a->script.subCount, 0xE0, Script_Init);
    for (int i = 0; i < a->script.subCount; i++)
    {
        a->script.subs[i].owner = &a->script;
        a->script.subs[i].base = (char *)a->script.base;
    }
    a->script.exitCode = 0;
    a->actions = (int *)(a->script.base + ((int *)a->script.base)[0]);
    a->aiStates = (int)a->script.base + ((int *)a->script.base)[1];
    a->rules = (void *)(a->script.base + ((int *)a->script.base)[2]);
    a->altRules = (void *)(a->script.base + ((int *)a->script.base)[3]);
    a->settings = (ActorSettings *)((int)a->script.base + ((int *)a->script.base)[4]);
    a->aiParams = (void *)((int)a->script.base + ((int *)a->script.base)[5]);
    tab[0] = (Eq *)((int)a->script.base + ((int *)a->script.base)[6]);
    tab[1] = (Eq *)((int)a->script.base + ((int *)a->script.base)[7]);
    tab[2] = (Eq *)((int)a->script.base + ((int *)a->script.base)[8]);
    tab[3] = (Eq *)((int)a->script.base + ((int *)a->script.base)[9]);
    int st = Area_GetFloor(g_GameState.area);
    { int *h = (int *)a->script.base;
    if (!st) { a->floorScript = (int)h + h[11]; h = (int *)a->script.base; } else { a->floorScript = (int)h + h[12]; h = (int *)a->script.base; }
    int p = h[13]; a->aiScript = (int)h + p; }
    a->f1BA4 = (int)a->script.base + ((int *)a->script.base)[14];
    if (player)
    {
        Actor_ResetAiScript(a, a->floorScript);
        Actor_ResetAiScript(a, a->aiScript);
    }
    a->respawnTime = 0;
    a->respawnEvent = -1;
    a->leader = 0;
    a->partner = 0;
    a->charaId = charaId;
    a->data = (void *)arg6;
    Chara_InitParams(a, arg7, arg6, 0);
    if (player && kind != 0 && kind != 1)
        Chara_InitMp(a);
    Chara_LoadModelFiles(data, CharaData_GetModelFlags(a->settings, id), 0, player, async);
    if (data->scriptSlot >= 0)
    {
        if (a->assetFlags & 2)
            sprintf(path, s_chr_s_04d_1d_1d_psp_ex_Im, name, variant, data->scriptSlot, 0);
        else
            sprintf(path, s_chr_s_04d_1d_1d_psp_Im, name, variant, data->scriptSlot, 0);
    }
    else
        sprintf(path, s_chr_s_04d_psp_Im, name, variant);
    CharaData_GetModel(data, &a->resource, path, async);
    a->modelVariant = variant;
    if (player)
        Model_SetScale(&a->resource, a->settings->modelScale);
    else
    {
        Actor_SetScale(a, a->settings->scale);
        Model_SetScale(&a->resource, a->settings->scale);
    }
    Model_SetFlags(&a->resource, 1);
    a->model = MotionSet_New(&a->resource, 8, async);
    if (player)
        ((Shp *)a->model)->flags |= 4;
    if (data->scriptSlot >= 0)
    {
        if (a->assetFlags & 2)
            sprintf(path, s_chr_s_0002_d_ex_mob, name, data->scriptSlot);
        else
            sprintf(path, s_chr_s_0002_d_mob, name, data->scriptSlot);
    }
    else
        sprintf(path, s_chr_s_0002_mob, name);
    int out;
    CharaData_GetMotionPak(data, 0, &out, path, 0, async);
    MotionSet_SetPak((Shp *)a->model, 0, out);
    if (a->settings->baseModel == 0)
        MotionSet_SetPak((Shp *)a->model, 2, CommonUi_GetMotionPak(0));
    else
        if (a->settings->baseModel == 1)
            MotionSet_SetPak((Shp *)a->model, 2, CommonUi_GetMotionPak(1));
    bool second = false;
    if (force)
    {
        if (a->settings->flags & 0x80)
            second = true;
    }
    else
        if ((a->settings->flags & 0x80) && func_0896B21C())
            second = true;
    if (second)
    {
        if (data->scriptSlot >= 0)
            sprintf(path, s_chr_s_0005_d_mob, name, data->scriptSlot);
        else
            sprintf(path, s_chr_s_0005_mob, name);
        CharaData_GetMotionPak(data, 4, &out, path, 0, async);
        MotionSet_SetPak((Shp *)a->model, 4, out);
    }
    a->variant = num;
    if ((a->settings->flags & 2) && player && a->scriptSlot + 10 < 32)
    {
        if (alt)
            sprintf(path, s_chr_s_obj_ex_dat, name);
        else
            sprintf(path, s_chr_s_obj_dat, name);
        FieldObj_LoadScript(path, a->scriptSlot + 10);
    }
    if (a->settings->flags & 4)
    {
        sprintf(path, s_chr_s_0004_tab, name);
        CharaData_GetUvAnimPak(data, (int *)&a->attachment, path, 0);
        MotionSet_SetUvAnims((Shp *)a->model, (int)a->attachment);
    }
    if (variant == 2 || variant == 3)
        a->textures = (void *)Chara_LoadTextures(id, num, variant, &a->resource, async);
    if (!((*(int *)&g_GameState.flags) & 0x40) || ((*(int *)&g_GameState.flags) & 0x80))
        a->effect = (void *)Shadow_Create(&a->resource);
    a->resource.position.x = 0.0f;
    a->resource.position.y = 0.0f;
    a->resource.position.z = 0.0f;
    Mat m;
    Vfpu_Mat4Identity(&m);
    memcpy(((Mat *)&a->right), &m, 0x40);
    Model_Update(&a->resource);
    if (player)
    {
        Actor_ClearButtons(a);
        Node *h = &g_ActorMgr[side].head;
        Actor *b = h->next->a;
        a->owner = b;
        a->nearestTarget = 0;
        Actor_CreateLookPose(a, b);
        if (!func_08821E40(id))
            Actor_InitLookAt(a);
    }
    else
        if (!quiet)
        {
            if (LookAtNpc_HasParams(id) == 1 && !func_08821E40(id))
                Actor_InitLookAtNpc(a, id);
        }
    if (a->settings->hasHands)
    {
        Actor_SetHands(a, 0, 0, 0);
        Actor_SetHands(a, 1, 0, 0);
    }
    Model_ShowMesh(&a->resource, s_shadowShape, 0);
    Model_ShowMesh(&a->resource, s_peafowl_bShape, 0);
    Actor_ShowWeapon(a, 0, 0);
    Actor_ShowWeapon(a, 1, 0);
    Actor_ShowWeapon(a, 2, 0);
    Actor_ShowWeapon(a, 3, 0);
    Actor_ShowWeapon(a, 4, 0);
    Actor_ShowWeapon(a, 5, 0);
    Actor_ShowWeapon(a, 6, 0);
    switch (id)
    {
    case 0:
    case 1:
        Actor_ShowGlasses(a, 0);
        break;
    }
    if (player)
    {
        switch (id)
        {
        case 17:
        case 18:
        case 21:
        case 22:
        case 23:
        case 24:
        case 27:
        case 28:
        case 29:
        case 30:
            Actor_SetHands(a, 0, 1, 0);
            Actor_SetHands(a, 1, 1, 0);
            break;
        }
    }
    Actor_SelectFace(a, 0);
    a->textureSet = (void *)data->script2.frameCode;
    Actor_SetBlinkMode(a, 0);
    Model_GetWorldMatrixById(&a->resource, 0x10, &m);
    a->footRestHeight = m.w.y;
    Actor_ShowCheek(a, 0);
    int scene = g_GameState.area;
    if (a->id == 15)
    {
        if (scene == 0x1F)
            Actor_SelectAnkle(a, 1);
        else
            Actor_SelectAnkle(a, 0);
    }
    else
        if (func_0896B0EC())
            Actor_SelectAnkle(a, 1);
        else
            Actor_SelectAnkle(a, 0);
    switch (a->settings->baseModel)
    {
    case 0:
        Model_SetBaseModel(&a->resource, g_CommonModelA);
        break;
    case 1:
        Model_SetBaseModel(&a->resource, g_CommonModelB);
        break;
    }
    a->groundNormal.x = 0.0f;
    a->groundNormal.y = 1.0f;
    a->groundNormal.z = 0.0f;
    for (int i = 0; i < 4; i++)
    {
        if (tab[i]->texture != -1)
        {
            int key = Model_GetTexture(&a->resource, tab[i]->texture);
            if (key)
            {
                Eq *e = tab[i];
                PaletteAnim_SetParams(a->slots + i, e->row, e->start, e->backwards, e->count, e->speed);
                PaletteAnim_SetTexture(&a->slots[i], key);
                Model_SetFlags(&a->resource, 0x1000);
            }
        }
    }
    if (player)
        func_0881F7B8(a);
    if (a->settings->flags & 0x100)
    {
        char buf[0x80];
        memset(buf, 0, 0x80);
        if (data->scriptSlot >= 0)
            sprintf(buf, s_chr_s_0000_d_fcb, Chara_GetSlot(id), data->scriptSlot);
        else
            sprintf(buf, s_chr_s_0000_fcb, Chara_GetSlot(id));
        int file = File_Load(buf, 0, 0, -1, 0, 0);
        if (file)
        {
            a->file = file;
            CharaAnimPaks_Load(a->animPaks, file, 0);
            ActorCallback_Set(a->materialAnimCallback, a, Chara_SetMaterialAnimById);
            a->resource.boneListener = (int)a->materialAnimCallback;
        }
    }
    if (a->settings->flags & 0x200)
    {
        char buf[0x80];
        memset(buf, 0, 0x80);
        if (data->scriptSlot >= 0)
            sprintf(buf, s_chr_s_0002_d_txb, Chara_GetSlot(id), data->scriptSlot);
        else
            sprintf(buf, s_chr_s_0002_txb, Chara_GetSlot(id));
        ActorTextures_Load(((char *)&a->eyeTextures), buf);
    }
    if (a->settings->flags & 0x400)
    {
        char buf[0x80];
        memset(buf, 0, 0x80);
        if (data->scriptSlot >= 0)
            sprintf(buf, s_chr_s_0003_d_txb, Chara_GetSlot(id), data->scriptSlot);
        else
            sprintf(buf, s_chr_s_0003_txb, Chara_GetSlot(id));
        ActorTextures_Load(((char *)&a->mouthTextures), buf);
    }
    if (a->settings->flags & 0x800)
    {
        char buf[0x80];
        memset(buf, 0, 0x80);
        if (data->scriptSlot >= 0)
            sprintf(buf, s_chr_s_0010_d_txb, Chara_GetSlot(id), data->scriptSlot);
        else
            sprintf(buf, s_chr_s_0010_txb, Chara_GetSlot(id));
        ActorTextures_Load(((char *)&a->costumeTextures), buf);
        a->costumeTextures.mode = 0;
    }
    else
        if (a->settings->flags & 0x1000)
        {
            char buf[0x80];
            memset(buf, 0, 0x80);
            if (data->scriptSlot >= 0)
                sprintf(buf, s_chr_s_0011_d_txb, Chara_GetSlot(id), data->scriptSlot);
            else
                sprintf(buf, s_chr_s_0011_txb, Chara_GetSlot(id));
            ActorTextures_Load(((char *)&a->costumeTextures), buf);
            a->costumeTextures.mode = (void *)1;
        }
    if (player && (a->settings->flags & 0x2000))
        Chara_LoadDungeonIcon(a->id, a->variant, (a->assetFlags & 2) != 0, async);
    Actor_InitCostume(a, id, g_Save.costumePart0, g_Save.costumePart1, g_Save.costumePart2, g_Save.glassColor, g_Save.legColor, g_Save.accessoryFlags, g_Save.accessoryFlags2);
    Actor_AttachDefaultEffect(a, id, num);
    return a;
}
