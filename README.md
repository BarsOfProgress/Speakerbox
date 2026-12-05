# Speakerbox

Speakerbox is an independent fork of [Strawberry Music Player](https://github.com/strawberrymusicplayer/strawberry), a desktop music player and library organizer built with Qt and GStreamer.

Credit for the original player goes to Jonas Kvinge and the Strawberry contributors. Strawberry itself builds on Clementine. Speakerbox keeps that development history and adds its own branding and interface changes. The source is distributed under the GPL. See [COPYING](COPYING).

## UI mockups

[Interactive preview](mockups/index.html) · [Dark mockup](mockups/dark.png) · [Light mockup](mockups/light.png)

The concepts show a playlist overview and a full-width playback bar. The native app uses a smaller refresh with new artwork, palette-aware surfaces, and updated playback controls.

Speakerbox starts with its own settings and collection. To import an existing music library, add its folders in **Settings → Collection**.

## :white_check_mark: Features

- Play and organize your music collection
- Support for WAV, FLAC, Ogg FLAC, WavPack, Ogg Vorbis, Opus, Ogg Speex, MPC, TrueAudio, AIFF, MP4/AAC, ALAC, MP3, ASF, Monkey’s Audio, and DSD (DSF/DSDIFF)
- Bit-perfect playback on Linux
- MPRIS2 / D-Bus remote control on Linux
- Native desktop notifications
- Advanced playlist management
- Smart and dynamic playlists
- Audio analyzer, equalizer, moodbar, and waveform seek bar
- Volume normalization with ReplayGain and EBU R128 loudness analysis
- Editing tags, and fetching missing tags via acoustic fingerprinting using [AcoustID](https://acoustid.org/) and [MusicBrainz](https://musicbrainz.org/)
- Album cover art from: [Last.fm](https://www.last.fm/), [MusicBrainz](https://musicbrainz.org/), [Discogs](https://www.discogs.com/), [Deezer](https://www.deezer.com/), [Tidal](https://www.tidal.com/), [Qobuz](https://www.qobuz.com/) and [Spotify](https://www.spotify.com/)
- Lyrics from: [Genius](https://genius.com/), [lyrics.ovh](https://lyrics.ovh/), [songlyrics](https://www.songlyrics.com/), [azlyrics](https://www.azlyrics.com/), [elyrics](https://www.elyrics.net/), [letras](https://www.letras.mus.br) and [lrclib.net](https://lrclib.net/)
- Audio format conversion (transcoding) to MP3, AAC, FLAC, Ogg Vorbis, Opus, Speex, WavPack, and ASF
- Music transfer to USB, MTP and iPod devices
- Scrobbling to [Last.fm](https://www.last.fm/), [ListenBrainz](https://listenbrainz.org/) and Subsonic
- Global keyboard shortcuts (Linux, macOS, and Windows)
- Discord Rich Presence
- Audio CD playback
- Integrated radio stream support for [Radio Paradise](https://radioparadise.com/), [SomaFM](https://somafm.com/) and [Radio Browser](https://www.radio-browser.info/)
- Streaming from Subsonic-compatible servers
- Unofficial Tidal, Spotify and Qobuz integration

---

## :gear: Requirements

To build Speakerbox from source, you’ll need:

**Dependencies:**
- C++20 compatible compiler
- [CMake 3.25 or higher](https://cmake.org/)
- [pkg-config](https://www.freedesktop.org/wiki/Software/pkg-config/) or [pkgconf](https://github.com/pkgconf/pkgconf)
- [GLib](https://developer.gnome.org/glib/)
- [OpenSSL](https://www.openssl.org/)
- [Qt 6.4 or higher](https://www.qt.io/) (Core, Concurrent, Gui, Widgets, Network, SQL, D-Bus)
- [SQLite 3.9 or higher](https://www.sqlite.org)
- [ALSA (Linux only)](https://www.alsa-project.org/)
- [GStreamer](https://gstreamer.freedesktop.org/)
- [TagLib 1.12 or higher](https://www.taglib.org/)
- [ICU](https://unicode-org.github.io/icu/)
- [uchardet](https://www.freedesktop.org/wiki/Software/uchardet/)
- [KDSingleApplication 1.1.0 or higher](https://github.com/KDAB/KDSingleApplication)

**Dependencies for optional features:**
- Fingerprinting & tagging: [Chromaprint](https://acoustid.org/chromaprint)
- Fast Spectrum Moodbar: [FFTW3](http://www.fftw.org/)
- PulseAudio integration: [PulseAudio](https://www.freedesktop.org/wiki/Software/PulseAudio/)
- Audio CD support: [libcdio](https://www.gnu.org/software/libcdio/)
- MTP devices: [libmtp](http://libmtp.sourceforge.net/)
- iPod Classic: [libgpod](http://www.gtkpod.org/libgpod/)
- EBU R128 normalization: [libebur128](https://github.com/jiixyj/libebur128)
- Secure password storage using libsecret on Linux/BSD: [libsecret](https://gnome.pages.gitlab.gnome.org/libsecret/)
- Pretty OSD on Wayland: [LayerShellQt 6](https://invent.kde.org/plasma/layer-shell-qt) and [Wayland](https://wayland.freedesktop.org/) (requires Qt 6.5 or higher)

Also install GStreamer plugins **base**, **good**, and optionally **bad**, **ugly** and **libav** for full codec support.

---

## Build from source

From the Speakerbox checkout, configure, build, and run the Linux app:

    cmake -S . -B build
    cmake --build build --parallel
    ./build/speakerbox

The Windows build uses the [upstream Visual Studio build tools](https://github.com/strawberrymusicplayer/strawberry-msvc-build-tools).
