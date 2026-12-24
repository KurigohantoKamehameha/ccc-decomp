extern char *g_Number;
extern void Number_Dtor(void *, int);

void Number_Delete(void) {
    if (g_Number != 0) {
        Number_Dtor(g_Number, 3);
        g_Number = 0;
    }
}
