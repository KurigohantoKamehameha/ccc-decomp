typedef struct Actor { int flags; char pad0[0xC]; char body[0x270]; char sound[4]; } Actor;
typedef struct Scene { char pad0[0x138]; Actor **begin; Actor **end; } Scene;
void func_0895F580(Scene *);
void func_088E3D3C(void *);
void func_088FBEE0(void *);
void func_088E3D6C(void *);

void func_08960C58(Scene *s)
{
    Actor **it;
    Actor **end;
    func_0895F580(s);
    it = s->begin;
    end = s->end;
    while (it != end) {
        Actor **next = it + 1;
        if (!((*it)->flags & 1) || (*it)->flags & 0x20) {
            it = next;
            continue;
        }
        func_088E3D3C((*it)->sound);
        func_088FBEE0((*it)->body);
        func_088E3D6C((*it)->sound);
        it = next;
    }
}
