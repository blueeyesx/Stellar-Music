#include <eikstart.h>
#include "StellarMusicApplication.h"
LOCAL_C CApaApplication* NewApplication() { return new CStellarMusicApplication; }
GLDEF_C TInt E32Main() { return EikStart::RunApplication(NewApplication); }
