#include "game/actor_params.h"
#include "game/servant_param_funcs.h"

ServantParam *ServantParam_Ctor(ServantParam *param)
{
    param->flags = 0;
    return param;
}
