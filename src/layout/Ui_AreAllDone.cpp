#include "game/advice_funcs.h"
#include "game/choice_funcs.h"
#include "game/day_end_funcs.h"
#include "game/day_result_funcs.h"
#include "game/name_entry_funcs.h"
#include "game/osioki_funcs.h"
#include "game/poem_funcs.h"
#include "game/progress_funcs.h"
#include "game/reizyu_funcs.h"
#include "game/sg_dir_funcs.h"
#include "game/sg_funcs.h"
#include "game/staff_roll_funcs.h"
#include "game/svt_select_funcs.h"
#include "game/ui_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif

int Ui_AreAllDone(void)
{
    if ((Poem_IsOpen() == 0) && (NameEntry_IsDone() == 0) && (SvtSelect_IsDone() != 0) && (DayResult_GetState() == 0) &&
        (Sg_IsDone() != 0) && (SgDir_IsDone() != 0) && (DayEnd_IsDone() != 0) && (Advice_IsDone() != 0) &&
        (Progress_IsDone() != 0) && (Reizyu_IsDone() == 0) && (StaffRoll_IsDone() != 0) && (Choice_IsActive() == 0) &&
        (Osioki_IsBusy() == 0)) {
        return 1;
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
