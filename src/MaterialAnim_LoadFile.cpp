#include "game/material_key.h"
#include "game/material_anim.h"

extern "C" MaterialAnimData *File_Load(void *, int, int, int, int, int);
extern "C" void MaterialAnim_Relocate(MaterialAnim *);

extern "C" void MaterialAnim_LoadFile(MaterialAnim *materialAnim, char *src)
{
    materialAnim->data = File_Load(src, 0, 0, -1, 0, 0);
    MaterialAnim_Relocate(materialAnim);
}
