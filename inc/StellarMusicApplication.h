#ifndef STELLARMUSICAPPLICATION_H
#define STELLARMUSICAPPLICATION_H
#include <aknapp.h>
class CStellarMusicApplication : public CAknApplication { public: TUid AppDllUid() const; private: CApaDocument* CreateDocumentL(); };
#endif
