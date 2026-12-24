extern int func_0897C300(void *, int *);
extern void func_08985F94(int);
extern void func_0896E640(void);

int func_0897E820(void *loader, int isMain)
{
    int status;
    for (;;) {
        func_0897C300(loader, &status);
        if (status != 1)
            break;
            func_08985F94(10);
            if (isMain)
                func_0896E640();
            else
                func_0896E640();
    }
    return status;
}
