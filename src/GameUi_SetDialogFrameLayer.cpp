extern "C" int DialogBox_SetFrameLayer(int);

extern "C" int GameUi_SetDialogFrameLayer(int a)
{
    return DialogBox_SetFrameLayer(a);
}
