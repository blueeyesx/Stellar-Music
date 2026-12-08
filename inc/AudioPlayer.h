#ifndef STELLARMUSICAUDIOPLAYER_H
#define STELLARMUSICAUDIOPLAYER_H
#include <e32base.h>
#include <mdaaudiosampleplayer.h>
#include <mda/common/audio.h>
// Playback depends on MMF controllers/codecs installed on the handset.
class CStellarAudioPlayer:public CBase,public MMdaAudioPlayerCallback{public:static CStellarAudioPlayer* NewL();~CStellarAudioPlayer();void OpenFileL(const TDesC& aFileName);void Play();void Pause();void Stop();void MapcInitComplete(TInt aError,const TTimeIntervalMicroSeconds& aDuration,TInt aVolume);void MapcPlayComplete(TInt aError);private:CStellarAudioPlayer();void ConstructL();CMdaAudioPlayerUtility* iPlayer;};
#endif
