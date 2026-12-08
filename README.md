# Stellar Music — Nokia E6 / Symbian Anna / ARMv6

Stellar Music is being ported from its original Avkon starter to the
[hpnkv/symbian-platform](https://github.com/hpnkv/symbian-platform) native
Symbian EKA2 toolchain.

## Current port status

- `native/` is the new CMake-based ARMv6 native Window Server application.
- The first native UI screen and a PCM audio-output diagnostic are implemented.
- The original `inc/`, `src/` and `group/` Avkon/MMF starter files are retained
  as reference material and are not part of the new native target.
- This is an early port milestone, not a completed music player.
- Music library scanning, MP3/AAC/M4A/FLAC decoding, playback controls,
  background playback, playlists, album art and device testing remain to be
  ported and verified.

## Build with symbian-platform

Use a Linux or macOS host supported by the upstream project, Python 3.11–3.14,
and an installed ARMv6 native SDK:

```sh
python3 -m venv ~/.venvs/symbian
source ~/.venvs/symbian/bin/activate
pip install symbian-platform
symbian doctor
symbian sdk install ~/dev/symbian-sdk --archive /path/to/native-sdk-archive.tar.gz
symbian app build --project ./native
```

The exact native SDK archive must match the host and be obtained from the
upstream [symbian-platform releases](https://github.com/hpnkv/symbian-platform/releases).
The project manifest selects `architecture = "armv6"`.

A successful ARM ELF/E32 build is not proof of handset compatibility. The SIS
must be packaged, inspected, installed and tested on a Nokia E6 running
Symbian Anna. Audio codec support must be verified independently; the current
audio test generates PCM and does not yet decode music files.
