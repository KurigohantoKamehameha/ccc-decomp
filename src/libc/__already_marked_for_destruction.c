extern void __abort_execution(int);
void __already_marked_for_destruction(void)
{
    __abort_execution(4);
}
