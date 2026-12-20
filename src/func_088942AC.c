extern char *D_08A28C80;
extern void func_08894710(void *, int);

void func_088942AC(void) {
    if (D_08A28C80 != 0) {
        func_08894710(D_08A28C80, 3);
        D_08A28C80 = 0;
    }
}
