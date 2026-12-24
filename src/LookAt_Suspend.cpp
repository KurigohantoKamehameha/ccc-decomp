extern "C" {
#define F(T, o) (*(T *)((char *)p + (o)))
void LookAt_ReadHeadPose(void *, int);
void LookAt_SetRange(void *, float);
void LookAt_SetHold(void *);

void LookAt_Suspend(void *p)
{
    if (!F(unsigned char, 0x242)) {
        F(int, 0x224) = F(int, 0x220);
        F(float, 0x234) = F(float, 0x230);
        LookAt_SetHold(p);
        F(unsigned char, 0x241) = 0;
        F(unsigned char, 0x23F) = F(unsigned char, 0x23E);
        LookAt_SetRange(p, 1000.0f);
        F(unsigned char, 0x23E) = 0;
        F(int, 0x220) = 3;
        F(float, 0x210) = 0.0f;
        F(float, 0x214) = 0.0f;
        F(float, 0x218) = 0.0f;
        F(unsigned char, 0x23C) = 1;
        F(unsigned char, 0x242) = 1;
        LookAt_ReadHeadPose(p, F(int, 4));
    }
}
}
