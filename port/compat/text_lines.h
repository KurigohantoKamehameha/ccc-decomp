// Dialogues on a wide picture. Their texts have line breaks made for the PSP's screen.
#ifndef PORT_TEXT_LINES_H
#define PORT_TEXT_LINES_H

struct RenderTask;
// The text with sentences that go on in the next line joined, where that saves a line. It is only good until the next call.
const char *TextLines_Get(const RenderTask *task);
// How many letters fit into a line
int TextLines_GetWrap(int wrap);

#endif
