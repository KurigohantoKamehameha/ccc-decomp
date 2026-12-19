struct Save { int f00; int f04; int f08; };
struct Item {
    int f00;
    int f04;
    int f08;
    int f0C;
    int f10;
    int f14;
    float f18;
    int f1C;
};
struct Obj {
    char pad0[0x3EC];
    struct Item items[2];
    int f42C;
};
struct Str3 { int a, b, c; };
extern struct Save g_Save;
extern int D_08A295A0[2];
extern struct Str3 D_089BCF78[2];
int func_088BD3BC(int);
int func_088BD49C(int);
void func_088D3AA0(struct Obj *o) {
    float y;
    int n;
    if (o->f42C > 0) return;
    y = 0.0f;
    n = 0;
    switch (g_Save.f08) {
    case 0:
        if (func_088BD3BC(0)) {
            o->items[0].f10 = 0x46;
            o->items[0].f14 = 0x42E;
            o->items[0].f00 = D_08A295A0[0];
            o->items[0].f04 = D_089BCF78[0].a;
            o->items[0].f08 = D_089BCF78[0].b;
            o->items[0].f0C = D_089BCF78[0].c;
            o->items[0].f18 = y;
            o->items[0].f1C = 0x14;
            n = 1;
        } else {
            y -= 21.0f;
        }
        if (func_088BD49C(0)) {
            o->items[n].f10 = 0x47;
            o->items[n].f14 = 0x42F;
            o->items[n].f00 = D_08A295A0[1];
            o->items[n].f04 = D_089BCF78[1].a;
            o->items[n].f08 = D_089BCF78[1].b;
            o->items[n].f0C = D_089BCF78[1].c;
            o->items[n].f18 = y;
            o->items[n].f1C = 0x15;
            n++;
        }
        break;
    case 1:
        if (func_088BD3BC(1)) {
            o->items[0].f10 = 0x46;
            o->items[0].f14 = 0x42E;
            o->items[0].f00 = D_08A295A0[0];
            o->items[0].f04 = D_089BCF78[0].a;
            o->items[0].f08 = D_089BCF78[0].b;
            o->items[0].f0C = D_089BCF78[0].c;
            o->items[0].f18 = y;
            o->items[0].f1C = 0x14;
            n = 1;
        } else {
            y -= 21.0f;
        }
        if (func_088BD49C(1)) {
            o->items[n].f10 = 0x48;
            o->items[n].f14 = 0x430;
            o->items[n].f00 = D_08A295A0[1];
            o->items[n].f04 = D_089BCF78[1].a;
            o->items[n].f08 = D_089BCF78[1].b;
            o->items[n].f0C = D_089BCF78[1].c;
            o->items[n].f18 = y;
            o->items[n].f1C = 0x16;
            n++;
        }
        break;
    }
    o->f42C = n;
}
