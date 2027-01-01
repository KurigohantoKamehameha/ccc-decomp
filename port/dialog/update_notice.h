// Says on the title screen that a newer version of the port is out. Only when the player wants that.
#ifndef PORT_UPDATE_NOTICE_H
#define PORT_UPDATE_NOTICE_H

#ifdef __cplusplus
extern "C" {
#endif

// Asks for the newest version in the background, if the player wants to know.
void UpdateNotice_Start(void);
// The player has just switched it on, so they get an answer in any case.
void UpdateNotice_Ask(void);
// The player wants to know now, whatever the setting says. The page with a newer version opens by itself.
void UpdateNotice_Check(void);
// Called for every picture of the title screen's menu, where the notice stays until the player presses something.
void UpdateNotice_ShowOnTitle(void);
// Called for every picture of the game.
void UpdateNotice_Answer(void);

#ifdef __cplusplus
}
#endif

#endif
