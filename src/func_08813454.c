typedef struct { char pad[0x9E4]; void *resource; } State;
typedef struct { int first, second; } Pair;
extern const Pair D_089A8A30[1];
extern int func_08813274(int, float *, float *, float *);
extern void Actor_SetGlassColor(State *, int, int);
extern int func_0880B5C4(State *);
extern void func_0880B550(State *, int, int);
int func_08813454(int id, State *s)
{
    float x, y, z;
    const Pair *pair;
    if (!s || !s->resource)
        return 0;
    x = 255.0f; y = 255.0f; z = 255.0f;
    if (!func_08813274(id, &x, &y, &z))
        return 0;
    int index = id - 1; pair = (const Pair *)((unsigned int)(index * 8) + (unsigned int)D_089A8A30);
    Actor_SetGlassColor(s, pair->first, pair->second);
    func_0880B550(s, id, func_0880B5C4(s));
    return 1;
}
