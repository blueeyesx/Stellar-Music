#include "StellarMusicAppUi.h"
#include "StellarMusicContainer.h"
#include <avkon.hrh>
void CStellarMusicAppUi::ConstructL(){BaseConstructL();iContainer=CStellarMusicContainer::NewL(ClientRect());AddToStackL(iContainer);}
CStellarMusicAppUi::~CStellarMusicAppUi(){if(iContainer){RemoveFromStack(iContainer);delete iContainer;}}
void CStellarMusicAppUi::HandleCommandL(TInt aCommand){switch(aCommand){case EAknSoftkeyExit:case EEikCmdExit:Exit();break;default:break;}}
