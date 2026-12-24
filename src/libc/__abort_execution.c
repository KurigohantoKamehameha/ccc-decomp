extern void func_08988028(void);
extern void func_0898C660(void);

void __abort_execution(void)
{
    func_08988028();
    func_0898C660();
    while (1)
        ;
}
