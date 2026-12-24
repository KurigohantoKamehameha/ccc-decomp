extern "C" {

typedef int s32;
typedef signed char s8;
typedef s32 M2C_UNK;
extern M2C_UNK g_GalleryText;
void Gallery_StaticInit(void)
{
  *((s32 *) (((s8 *) (&g_GalleryText)) + 4)) = (*((s32 *) (((s8 *) (&g_GalleryText)) + 0)) = 0);
}

}
