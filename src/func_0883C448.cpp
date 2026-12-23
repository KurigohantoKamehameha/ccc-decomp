struct Mat { int m[16]; };
extern "C" void func_0883BB84(Mat *,void *);
extern "C" void Effect_SetMatrix(void *,Mat *);
extern "C" int func_0883C448(void *target)
{
    int one = 1;
    if (target) {
        Mat copy;
        Mat result;
        func_0883BB84(&result, target);
        copy = result;
        Effect_SetMatrix(target, &copy);
    }
    return one;
}
