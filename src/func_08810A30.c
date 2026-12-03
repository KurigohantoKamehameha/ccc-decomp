#define F(T, o) (*(T *)((char *)p + (o)))
void func_08810F3C(void *, int);
void func_08810CDC(void *, float);
void func_08810D9C(void *);
void func_08810A30(void *p)
{
    if (!F(unsigned char, 0x242)) {
        F(int, 0x224) = F(int, 0x220);
        F(float, 0x234) = F(float, 0x230);
        func_08810D9C(p);
        F(unsigned char, 0x241) = 0;
        F(unsigned char, 0x23F) = F(unsigned char, 0x23E);
        func_08810CDC(p, 1000.0f);
        F(unsigned char, 0x23E) = 0;
        F(int, 0x220) = 3;
        F(float, 0x210) = 0.0f;
        F(float, 0x214) = 0.0f;
        F(float, 0x218) = 0.0f;
        F(unsigned char, 0x23C) = 1;
        F(unsigned char, 0x242) = 1;
        func_08810F3C(p, F(int, 4));
    }
}
