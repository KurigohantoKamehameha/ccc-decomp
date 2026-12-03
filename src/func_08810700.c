#define F(T, o) (*(T *)((char *)p + (o)))
void func_08810F3C(void *);
void func_08810CDC(void *, float);
void func_08810BAC(void *, int);
void func_08810700(void *p, float f, int a, int b, int c)
{
    float x, y;
    F(int, 4) = a;
    F(int, 8) = b;
    func_08810F3C(p);
    x = F(float, 0x1D0);
    y = F(float, 0x1D4);
    F(float, 0xC) = x;
    F(float, 0x18) = x; F(float, 0x10) = 0.0f;
    F(float, 0x3C) = y;
    F(float, 0x48) = y; F(float, 0x40) = 0.0f;
    func_08810CDC(p, f);
    func_08810BAC(p, -1);
    F(int, 0x278) = c;
}
