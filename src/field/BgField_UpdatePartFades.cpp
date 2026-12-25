#include "game/dungeon_map.h"
#include "game/save.h"
#include "game/block_cell.h"
#include "game/vec.h"
#include "game/bg_field.h"
#include "game/game_flags.h"
#include "game/bg_field_funcs.h"
#include "game/design_data_funcs.h"
#include "game/field_funcs.h"
#include "game/vfpu_funcs.h"
#include "game/vec_ops.h"

using namespace vec_ops;

struct Ent {
    int f0;
    unsigned char on;
    char p[3];
    float a;
    char q[0xC];
    Vec3WA *pos;
};

void BgField_UpdatePartFades(BgField *bgField, Vec3WA *pos, float cellSize)
{
    Vec3WA delta;
    Vec3WA t;
    Vec3WA *pt = &t;
    if ((((int)g_GameState.flags) & GAME_DUNGEON) && pos && ((DungeonMap *)bgField->map) &&
        ((DungeonMap *)bgField->map)->design) {
        DungeonMapGrid *grid = ((DungeonMapGrid *)((DungeonMap *)bgField->map)->grid);
        int cellX = (int)((pos->x - grid->originX) / cellSize);
        float originZ = grid->originZ;
        int cellZ = (int)((pos->z - originZ) / cellSize);
        int width = grid->width;
        int height = grid->height;
        int radius = 8;
        int x0, x1, z0, z1;
        if (Field_HasFlag(0x80000))
            radius = 16;
        int partCount = DesignData_GetPartCount((DesignData *)(((DungeonMap *)bgField->map)->design));
        BgField_ClearPartFades(bgField);
        if (partCount >= 11) {
            x0 = cellX - radius;
            if (x0 < 0)
                x0 = 0;
            x1 = cellX + radius;
            if (x1 >= width)
                x1 = width;
            z0 = cellZ - radius;
            if (z0 < 0)
                z0 = 0;
            z1 = cellZ + radius;
            if (z1 >= height)
                z1 = height;
        } else {
            x0 = 0;
            width = 1;
            x1 = 1;
            z0 = 0;
            z1 = 1;
        }
        BlockCell *cells = ((BlockCell *)((DungeonMap *)bgField->map)->cells);
        Ent *ents = ((Ent *)((DungeonMap *)bgField->map)->entries);
        if (cells && ents) {
            int count = DesignData_GetPartCount((DesignData *)(((DungeonMap *)bgField->map)->design));
            float zero = 0.0f;
            float dist = 15.0f;
            if (Field_HasFlag(0x80000))
                dist = 30.0f;
            if (count < 11) {
                for (int i = 0; i < count; i++)
                    ents[i].a = 1.0f;
            } else {
                for (int z = z0; z < z1; z++) {
                    for (int x = x0; x < x1; x++) {
                        int at = z * width + x;
                        BlockCell *cell = cells + at;
                        int num = cell->count;
                        for (int k = 0; k < num; k++) {
                            Ent *entry = &ents[cell->indices[k]];
                            entry->on = 1;
                            if (entry->pos) {
                                Sub(t, *entry->pos, *pos);
                                delta = t;
                                delta.y = zero;
                                float len = Vfpu_Fabsf(Length(delta));
                                if (dist <= len) {
                                    len -= dist;
                                    if (!(len < 5.0f)) {
                                        len = 1.0f - (len - 5.0f) / 5.0f;
                                        entry->a = len;
                                        if (len < zero)
                                            entry->a = zero;
                                    } else {
                                        entry->a = 1.0f;
                                    }
                                } else {
                                    entry->a = 1.0f;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
