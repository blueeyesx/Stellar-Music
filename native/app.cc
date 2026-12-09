#include <e32base.h>

#include "ui.h"

namespace {
TInt RunAudioLibraryCheck(void* /* context */) {
  // Load the MMF audio stream client dynamically so a missing or incompatible
  // DLL is reported by the diagnostic button instead of preventing app startup.
  RLibrary audio_library;
  const TInt error = audio_library.Load(_L("mediaclientaudiostream.dll"));
  if (error == KErrNone) audio_library.Close();
  return error;
}
}  // namespace

int main() {
  return stellar_music_ui::Show(
      _L("STELLAR MUSIC"),
      _L("MMF AUDIO LIBRARY TEST"),
      _L("Nokia E6 | Symbian Anna | ARMv6"),
      _L("AUDIO DLL LOAD OK"), &RunAudioLibraryCheck, nullptr);
}
