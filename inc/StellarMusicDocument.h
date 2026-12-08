#ifndef STELLARMUSICDOCUMENT_H
#define STELLARMUSICDOCUMENT_H
#include <akndoc.h>
class CStellarMusicDocument : public CAknDocument { public: static CStellarMusicDocument* NewL(CEikApplication& aApp); private: CStellarMusicDocument(CEikApplication& aApp); CEikAppUi* CreateAppUiL(); };
#endif
