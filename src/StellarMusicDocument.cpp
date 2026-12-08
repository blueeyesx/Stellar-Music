#include "StellarMusicDocument.h"
#include "StellarMusicAppUi.h"
CStellarMusicDocument::CStellarMusicDocument(CEikApplication& aApp):CAknDocument(aApp){}
CStellarMusicDocument* CStellarMusicDocument::NewL(CEikApplication& aApp){return new(ELeave) CStellarMusicDocument(aApp);}
CEikAppUi* CStellarMusicDocument::CreateAppUiL(){return new(ELeave) CStellarMusicAppUi;}
