#include "StellarMusicApplication.h"
#include "StellarMusicDocument.h"
const TUid KUidStellarMusicApp={0xE000A101};
TUid CStellarMusicApplication::AppDllUid() const { return KUidStellarMusicApp; }
CApaDocument* CStellarMusicApplication::CreateDocumentL() { return CStellarMusicDocument::NewL(*this); }
