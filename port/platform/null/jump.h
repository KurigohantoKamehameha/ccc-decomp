#pragma once

// Test shortcuts into the game: --area FRAME:AREA:ENTRY goes to an area, --battle FRAME fights the nearest enemy.
// Both can be given as a list with commas.
#ifdef __cplusplus
extern "C" {
#endif
void Jump_ReadArguments(int argc, char **argv);
void Jump_Update(int frame);
#ifdef __cplusplus
}
#endif
