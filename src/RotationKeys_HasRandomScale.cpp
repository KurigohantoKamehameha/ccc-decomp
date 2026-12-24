#include "game/rotation_keys_funcs.h"

unsigned short RotationKeys_HasRandomScale(char *p)
{
    p -= 14;
    return *(unsigned short *)p;
}
