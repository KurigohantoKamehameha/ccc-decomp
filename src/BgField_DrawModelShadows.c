typedef struct Actor { int flags; char pad0[0xC]; char body[0x270]; char sound[4]; } Actor;
typedef struct Scene { char pad0[0x144]; Actor **begin; Actor **end; } Scene;
void func_088E3D3C(void *);
void Model_DrawLists(void *);
void func_088E3D6C(void *);

void BgField_DrawModelShadows(Scene *s)
{
    Actor **it = s->begin;
    Actor **end = s->end;
    while (it != end) {
        Actor **next = it + 1;
        if (!((*it)->flags & 1) || (*it)->flags & 0x20) {
            it = next;
            continue;
        }
        func_088E3D3C((*it)->sound);
        Model_DrawLists((*it)->body);
        func_088E3D6C((*it)->sound);
        it = next;
    }
}
