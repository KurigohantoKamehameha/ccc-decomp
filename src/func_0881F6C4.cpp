struct Packet {
    unsigned char a;
    int b,c,d;
    void *skill;
    int f14,f18,f1C;
    unsigned char f20;
    int f24,f28,f2C,f30,f34,f38;
    float f3C;
    int f40;
    Packet()
    {
        d = -1; c = -1; a = 0;
        f18 = 0; f14 = 0; f1C = 0; f20 = 0;
        f40 = 0; f38 = 0; f34 = 0; f30 = 0; f2C = 0; f28 = 0;
        f24 = 0; f3C = 0;
    }
};
extern "C" void *Actor_FindByKind(int);
extern "C" int SkillData_Get12(void *);
extern "C" int func_08966F44(int);
extern "C" void func_08966CB4(void *, int, int, int);
extern "C" void func_0881F4C4(Packet *);
extern "C" int func_0881F6C4(void *skill, int arg)
{
    Actor_FindByKind(0);
    Packet p;
    int one = 1;
    p.b = one;
    p.skill = skill;
    if (func_08966F44(SkillData_Get12(skill)))
        func_08966CB4(skill, SkillData_Get12(skill), arg, 1);
    func_0881F4C4(&p);
    return one;
}
