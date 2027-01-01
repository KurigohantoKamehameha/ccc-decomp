#pragma once

// Test shortcuts into the game:
//   --area FRAME:AREA:ENTRY   goes to an area
//   --battle FRAME            fights an enemy of the area
//   --scene FRAME:NUMBER      plays one of the story scenes of the area and stops after it
//   --event FRAME:PLACE       plays the scene that has this place of the script, in hexadecimal, from there on
//   --talk FRAME:PLACE        plays a conversation of the area's own script from there on, behind its opening questions
//   --movie FRAME:NUMBER      plays one of the movies
//   --shop FRAME              opens the shop
//   --story FILE              plays the scenes listed in a file (area, scene, progress) in one go, from frame --story-from
//   --story-notes FILE        what the scenes note at each step (progress, f or v, id, value), for the steps that are left out
//   --money N                 begins with this much money
//   --answer N                gives the answer N (from 0) to every question, or the last one if there are fewer
//   --servant ID:LEVEL        changes the partner on the way to an area
//   --progress NUMBER         changes the place in the story: chapter * 1000 + scene
//   --run FRAME:PLACE         runs the area's script from a place in it, in hexadecimal
//   --hidden                  leaves characters away whom the story has hidden
//   --items                   gives three of every item and costume
//   --win                     leaves every enemy with a single hit point
//   --skills                  turns attacks into skills and code casts, and nobody gets weaker
//   --flag FLAG:VALUE         sets a flag of the story on the way to an area, in hexadecimal
//   --enemy ID                changes who the battle is against
// Areas, battles, runs and flags can be lists with commas.
#ifdef __cplusplus
extern "C" {
#endif
void Jump_ReadArguments(int argc, char **argv);
// Returns 0 when there is nothing left to do.
int Jump_Update(int frame);
int Jump_IsFighting(void);
// The story run presses nothing there, or it would talk to the nearest thing forever.
int Jump_IsWalking(void);
int Jump_IsNaming(void);
#ifdef __cplusplus
}
#endif
