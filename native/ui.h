#ifndef STELLAR_MUSIC_NATIVE_UI_H_
#define STELLAR_MUSIC_NATIVE_UI_H_

#include <e32std.h>
#include <absl/base/nullability.h>

namespace stellar_music_ui {
using FeatureAction = TInt (*absl_nonnull)(void* absl_nullable context);
TInt Show(const TDesC& title, const TDesC& action, const TDesC& evidence,
          const TDesC& result_caption, FeatureAction feature,
          void* absl_nullable context);
}  // namespace stellar_music_ui

#endif  // STELLAR_MUSIC_NATIVE_UI_H_
