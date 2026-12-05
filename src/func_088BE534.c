typedef struct { char pad[0xF0]; int selected; } State;
extern void *Actor_FindByKind(int);
extern void *func_088286D4(void *, int, int);
extern int func_088BE73C(State *, void *);
extern int SkillData_Get0E(void *);
extern int SkillData_Get0C(void *);
extern int func_088BFC2C(State *, int, int);
int func_088BE534(State *s, int id)
{
    void *actor = Actor_FindByKind(0);
    int selected = s->selected;
    void *skill;
    int first, second;
    if (id >= 0)
        selected = id;
    int one = 1;
    skill = func_088286D4(actor, selected, 1);
    if (func_088BE73C(s, skill) == one)
        return 0;
    first = SkillData_Get0E(skill);
    second = SkillData_Get0C(skill);
    return func_088BFC2C(s, first, second);
}
