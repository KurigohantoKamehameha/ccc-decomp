#include "game/stl.h"
struct Item;
struct Obj { int f0; List<Item *> l; char p8[0x54 - 8]; int f54; int f58; char p5C[0x1EC - 0x5C]; int f1EC; };
extern "C" void func_088CC6F0(void);
extern "C" void func_088CB790(void);
extern "C" void func_08871F14(void);
extern "C" void func_0896130C(void);
extern "C" void func_0895BA58(void);
extern "C" void func_08965CCC(void);
extern "C" void func_08965D20(void);
extern "C" void func_08969E14(void);
extern "C" void func_08959EE8(void);
extern "C" void func_08958420(void);
extern "C" void func_0895C190(void);
extern "C" void Chara_InitCommon(void);
extern "C" void *func_0890F454(Obj *, int);
extern "C" void func_0890F1EC(void *, unsigned char);
extern "C" void List_PushBack(void *, void *);
extern "C" void func_0890F160(void *, int);
extern "C" void *D_08A29A48;
extern "C" void func_08968060(Obj *o)
{
    func_088CC6F0();
    func_088CB790();
    func_08871F14();
    o->f54 = 0;
    o->f58 = 0;
    func_0896130C();
    func_0895BA58();
    func_08965CCC();
    func_08965D20();
    func_08969E14();
    func_08959EE8();
    func_08958420();
    func_0895C190();
    Chara_InitCommon();
    for (int i = 0; i < (int)o->l.size(); i++)
        func_0890F1EC(func_0890F454(o, i), 0);
    o->f1EC = 0;
    List_PushBack(D_08A29A48, o);
    func_0890F160(o, 3);
}
