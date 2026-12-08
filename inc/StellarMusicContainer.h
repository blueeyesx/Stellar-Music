#ifndef STELLARMUSICCONTAINER_H
#define STELLARMUSICCONTAINER_H
#include <coecntrl.h>
class CStellarMusicContainer:public CCoeControl{public:static CStellarMusicContainer* NewL(const TRect& aRect);~CStellarMusicContainer();private:void ConstructL(const TRect& aRect);void Draw(const TRect& aRect) const;};
#endif
