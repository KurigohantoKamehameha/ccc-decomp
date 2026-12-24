extern "C" {

extern int g_ItemMenuText;
void ItemMenu_StaticInit(void)
{
    *((int *) (((signed char *) (&g_ItemMenuText)) + 4)) = (*((int *) (((signed char *) (&g_ItemMenuText)) + 0)) = 0);
}

}
