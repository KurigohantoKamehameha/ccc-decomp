int func_089933E4(void *p)
{
    int result = 0;

    if (p != 0) result = -1;
    __asm__ volatile(".set push\n.set noreorder\nnop\nnop\n.set pop\n");
    return result;
}
