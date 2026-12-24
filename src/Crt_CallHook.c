extern void (*D_08A21268)(void) __attribute__((weak));

int Crt_CallHook(void)
{
    if (&D_08A21268)
        D_08A21268();
    return 0;
}
