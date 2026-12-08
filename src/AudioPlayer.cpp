#include "AudioPlayer.h"
CStellarAudioPlayer::CStellarAudioPlayer():iPlayer(NULL){}
CStellarAudioPlayer* CStellarAudioPlayer::NewL(){CStellarAudioPlayer* s=new(ELeave) CStellarAudioPlayer;CleanupStack::PushL(s);s->ConstructL();CleanupStack::Pop(s);return s;}
void CStellarAudioPlayer::ConstructL(){}
CStellarAudioPlayer::~CStellarAudioPlayer(){delete iPlayer;}
void CStellarAudioPlayer::OpenFileL(const TDesC& f){delete iPlayer;iPlayer=NULL;iPlayer=CMdaAudioPlayerUtility::NewFilePlayerL(f,*this);}
void CStellarAudioPlayer::Play(){if(iPlayer)iPlayer->Play();}
void CStellarAudioPlayer::Pause(){if(iPlayer)iPlayer->Pause();}
void CStellarAudioPlayer::Stop(){if(iPlayer)iPlayer->Stop();}
void CStellarAudioPlayer::MapcInitComplete(TInt e,const TTimeIntervalMicroSeconds& /*d*/,TInt /*v*/){if(e==KErrNone&&iPlayer){}}
void CStellarAudioPlayer::MapcPlayComplete(TInt /*e*/){}
