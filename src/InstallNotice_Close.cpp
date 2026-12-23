struct Obj { char pad[0x48]; int state; };
extern "C" void func_0896C314(int);

extern "C" void InstallNotice_Close(Obj *p)
{
    p->state = 0;
    func_0896C314(0);
}
