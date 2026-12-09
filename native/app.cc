#include <e32base.h>

#include "ui.h"

namespace {
TInt RunStartupCheck(void* /* context */) {
  // Audio is deliberately excluded from this diagnostic build.
  return KErrNone;
}
}  // namespace

int main() {
  return stellar_music_ui::Show(
      _L("STELLAR MUSIC"),
      _L("NATIVE SYMBIAN STARTUP TEST"),
      _L("Nokia E6 | Symbian Anna | ARMv6"),
      _L("STARTUP CHECK OK"), &RunStartupCheck, nullptr);
}
