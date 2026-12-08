#include "StellarMusicContainer.h"
#include <eikenv.h>
#include <gdi.h>
CStellarMusicContainer* CStellarMusicContainer::NewL(const TRect& aRect){CStellarMusicContainer* self=new(ELeave) CStellarMusicContainer;CleanupStack::PushL(self);self->ConstructL(aRect);CleanupStack::Pop(self);return self;}
void CStellarMusicContainer::ConstructL(const TRect& aRect){CreateWindowL();SetRect(aRect);ActivateL();}
CStellarMusicContainer::~CStellarMusicContainer(){}
void CStellarMusicContainer::Draw(const TRect& aRect) const{CWindowGc& gc=SystemGc();gc.SetClippingRect(aRect);gc.SetBrushStyle(CGraphicsContext::ESolidBrush);gc.SetBrushColor(TRgb(12,14,28));gc.Clear(aRect);const CFont* f=CEikonEnv::Static()->NormalFont();gc.UseFont(f);gc.SetPenColor(TRgb(90,210,255));gc.DrawText(_L("STELLAR MUSIC"),TPoint(18,38));gc.SetPenColor(TRgb(220,225,245));gc.DrawText(_L("Nokia E6 | Symbian Anna | ARMv6"),TPoint(18,68));gc.DiscardFont();}
