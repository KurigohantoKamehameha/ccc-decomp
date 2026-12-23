extern char *D_08A28C80;
extern void Number_Dtor(void *, int);

void Number_Delete(void) {
    if (D_08A28C80 != 0) {
        Number_Dtor(D_08A28C80, 3);
        D_08A28C80 = 0;
    }
}
