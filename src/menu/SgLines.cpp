#include "game/ref.h"
#include "game/array_funcs.h"
#include "game/sg.h"
#include "game/sg_line_funcs.h"
#include "game/sg_lines_funcs.h"

SgLine *SgLines_Ctor(SgLine *lines)
{
    __vec_new(lines, 22, sizeof(SgLine), SgLine_Ctor);
    SgLines_Clear((SgLine(*)[2])lines);
    return lines;
}

void SgLines_Clear(SgLine (*rows)[2])
{
    int i, j;
    for (i = 0; i < 11; i++)
        for (j = 0; j < 2; j++)
            SgLine_Clear(&rows[i][j]);
}
