#include "game/sg.h"
#include "game/sg_line_funcs.h"
#include "game/sg_lines_funcs.h"

void SgLines_Clear(SgLine (*rows)[2])
{
    int i, j;
    for (i = 0; i < 11; i++)
        for (j = 0; j < 2; j++)
            SgLine_Clear(&rows[i][j]);
}
