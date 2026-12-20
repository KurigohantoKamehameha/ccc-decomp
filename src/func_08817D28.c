typedef struct Actor { char pad[0x930]; struct Actor *first,*second; } Actor;
typedef struct { char pad[8]; int id, model; char gap10[0xCB6]; short option; } Save;
extern Save g_Save;
extern char D_08A282F0[1];
extern float D_08A28300;
extern Actor *Chara_LoadModel(void *,void *,int,int,int,int,void *,short,void *,int,int,void *,void *,void *,void *);
extern void Actor_SetPosVec(Actor *, void *);
extern void Actor_SetRotY(Actor *, float);
extern Actor *Actor_FindByKind(int);
extern void Var_Set(int,int);
void func_08817D28(int model)
{
    Save *save = &g_Save;
    int id = save->id;
    if (id != -1) {
        Actor *actor = Chara_LoadModel(0, 0, id, -1, -1, 1, 0, save->option, 0, model, 1, 0, 0, 0, 0);
        if (actor) {
            Actor *other;
            Actor_SetPosVec(actor, D_08A282F0);
            Actor_SetRotY(actor, D_08A28300);
            other = Actor_FindByKind(1);
            if (other) {
                other->first = actor;
                actor->second = other;
            }
        }
    }
    save->model = model;
    Var_Set(0x12, model);
}
