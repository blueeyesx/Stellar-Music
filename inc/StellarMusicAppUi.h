#ifndef STELLARMUSICAPPUI_H
#define STELLARMUSICAPPUI_H
#include <aknappui.h>
class CStellarMusicContainer;
class CStellarMusicAppUi:public CAknAppUi{public:void ConstructL();~CStellarMusicAppUi();private:void HandleCommandL(TInt aCommand);CStellarMusicContainer* iContainer;};
#endif
