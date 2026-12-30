#pragma once

// Test shortcuts into the game:
//   --area FRAME:AREA:ENTRY   goes to an area
//   --battle FRAME            fights an enemy of the area
//   --scene FRAME:NUMBER      plays one of the story scenes of the area and stops after it
//   --servant ID:LEVEL        changes the partner on the way to an area
//   --progress NUMBER         changes the place in the story: chapter * 1000 + scene
//   --enemy ID                changes who the battle is against
// The first two can be lists with commas.
#ifdef __cplusplus
extern "C" {
#endif
void Jump_ReadArguments(int argc, char **argv);
// Returns 0 when there is nothing left to do.
int Jump_Update(int frame);
#ifdef __cplusplus
}
#endif
