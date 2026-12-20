struct Actor { char pad[0x1C04]; virtual void Refresh(); };
struct Save { int f0, f4; int partner; };
struct Ui { char p[0x70]; float zoom; unsigned char active; };
extern "C" Save g_Save;
extern "C" Actor *Actor_FindById(int);
extern "C" int func_088BB740(void);
extern "C" int func_088BB76C(void);
extern "C" void func_0880B60C(Actor *, int);
extern "C" void func_088CD41C(Ui *u)
{
    if (u->active) {
        int id = g_Save.partner;
        if (id != -1) {
            Actor *a = Actor_FindById(id);
            if (a) {
                if (func_088BB740()) u->zoom += 0.2f;
                else if (func_088BB76C()) u->zoom -= 0.2f;
                a->Refresh();
                func_0880B60C(a, 0);
            }
        }
    }
}
