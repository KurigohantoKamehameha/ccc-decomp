#include "game/actor_params.h"

extern "C" ServantParam *ServantParam_Ctor(ServantParam *param)
{
    param->flags = 0;
    return param;
}
