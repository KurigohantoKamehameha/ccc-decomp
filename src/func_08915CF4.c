extern int D_08A2A118;
int func_08917538(int);
int func_089184F8(int);
int func_08918054(int);
int func_08915DE8(int);
void func_08916F04(int);
void func_08916E94(int);
int func_08915CF4(int *a, int b, int c)
{
    int r;
    if (D_08A2A118 == 1) {
        if ((!func_08917538(a[0]) && !func_089184F8(a[1]) && func_08918054(b)) || func_08915DE8(c) == 1) {
            func_08916F04(c);
            func_08916E94(c);
            r = 1;
        } else {
            r = -1;
        }
    } else {
        if ((!func_08917538(a[0]) && func_08918054(b)) || func_08915DE8(c) == 1) {
            func_08916F04(c);
            r = 1;
        } else {
            r = -1;
        }
    }
    return r;
}
