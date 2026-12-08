#include <absl/base/nullability.h>
#include <e32base.h>
#include <mda/common/audio.h>
#include <mdaaudiooutputstream.h>

#include "ui.h"

namespace {
class AudioProbe final : public MMdaAudioOutputStreamCallback {
 public:
  ~AudioProbe() { delete stream_; }

  TInt PlayTestTone() {
    for (TInt sample = 0; sample < 2000; ++sample) {
      const TInt value = sample % 32 < 16 ? 1000 : -1000;
      samples_.Append(static_cast<TUint8>(value & 255));
      samples_.Append(static_cast<TUint8>((value >> 8) & 255));
    }
    stream_ = CMdaAudioOutputStream::NewL(*this);
    User::LeaveIfError(stream_->KeepOpenAtEnd());
    settings_.iSampleRate = TMdaAudioDataSettings::ESampleRate8000Hz;
    settings_.iChannels = TMdaAudioDataSettings::EChannelsMono;
    stream_->Open(&settings_);
    CActiveScheduler::Start();
    return error_;
  }

  void MaoscOpenComplete(TInt error) override {
    if (error == KErrNone) {
      stream_->SetVolume(stream_->MaxVolume() / 8);
      TRAP(error, stream_->WriteL(samples_));
    }
    if (error != KErrNone) {
      error_ = error;
      CActiveScheduler::Stop();
    }
  }
  void MaoscBufferCopied(TInt error, const TDesC8&) override {
    if (error != KErrNone) {
      error_ = error;
      CActiveScheduler::Stop();
    } else if (const TInt stopped = stream_->RequestStop(); stopped != KErrNone) {
      error_ = stopped;
      CActiveScheduler::Stop();
    }
  }
  void MaoscPlayComplete(TInt error) override {
    error_ = error == KErrUnderflow ? KErrNone : error;
    CActiveScheduler::Stop();
  }

 private:
  CMdaAudioOutputStream* absl_nullable stream_ = nullptr;
  TMdaAudioDataSettings settings_;
  TBuf8<4000> samples_;
  TInt error_ = KErrNone;
};

int RunAudioTest(void* absl_nullable) {
  CActiveScheduler scheduler;
  CActiveScheduler::Install(&scheduler);
  AudioProbe audio;
  TRAPD(error, error = audio.PlayTestTone());
  CActiveScheduler::Install(nullptr);
  return error;
}
}  // namespace

int main() {
  CTrapCleanup* cleanup = CTrapCleanup::New();
  if (cleanup == nullptr) return KErrNoMemory;
  const TInt result = stellar_music_ui::Show(
      _L("STELLAR MUSIC"),
      _L("NATIVE SYMBIAN AUDIO ENGINE"),
      _L("Nokia E6 | Symbian Anna | ARMv6"),
      _L("AUDIO OUTPUT OK"), &RunAudioTest, nullptr);
  delete cleanup;
  return result;
}
