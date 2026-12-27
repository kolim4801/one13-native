#include "ja2_bink.h"

#include "Types.h"
#include "FileMan.h"
#include "video.h"
#include "vsurface_private.h"
#include "Cinematics Bink.h"

#include <vfs/Core/vfs.h>
#include <vfs/Core/vfs_file_raii.h>

#include <exception>
#include <new>
#include <vector>

struct Ja2nPcmStream;
Ja2nPcmStream *ja2n_audio_pcm_open(unsigned long rate, int channels, int bits);
void ja2n_audio_pcm_push(Ja2nPcmStream *stream, const unsigned char *pcm, size_t len);
bool ja2n_audio_pcm_playing(Ja2nPcmStream *stream);
void ja2n_audio_pcm_close(Ja2nPcmStream *stream);

struct BinkAudioState {
  Ja2nPcmStream *stream = nullptr;
};

namespace {

void feed_audio(BinkAudioState *&audio, const unsigned char *pcm, unsigned long len,
                unsigned long rate, int channels, int bits) {
  if (!audio) audio = new (std::nothrow) BinkAudioState;
  if (!audio) return;
  if (!audio->stream) audio->stream = ja2n_audio_pcm_open(rate, channels, bits);
  ja2n_audio_pcm_push(audio->stream, pcm, len);
}

bool end_audio(BinkAudioState *audio) { return !ja2n_audio_pcm_playing(audio->stream); }

void cancel_audio(BinkAudioState *audio) {
  ja2n_audio_pcm_close(audio->stream);
  delete audio;
}

const BinkAudioBackend backend{feed_audio, end_audio, cancel_audio};
struct Slot {
  BINKFLIC flic{};
  bool last_frame_drawn = false;
};

Slot slots[4];
HWND window;
UINT32 screen_height;

HBINK open_vfs(const CHAR8 *filename) {
  if (!filename) return nullptr;
  try {
    const vfs::Path path(filename);
    if (!getVFS()->fileExists(path)) return nullptr;
    vfs::COpenReadFile file(path);
    const auto size = file->getSize();
    if (!size || size > 256u * 1024u * 1024u) return nullptr;
    std::vector<vfs::Byte> bytes(size);
    if (file->read(bytes.data(), size) != size) return nullptr;
    return ja2n_bink_open_memory(reinterpret_cast<const unsigned char *>(bytes.data()), bytes.size());
  } catch (const std::exception &) {
    return nullptr;
  }
}

bool draw_frame(BINKFLIC &flic) {
  HVSURFACE video_surface;
  if (!GetVideoSurface(&video_surface, FRAME_BUFFER)) return false;
  auto *surface = GetVideoSurfaceDDSurface(video_surface);
  if (!surface) return false;
  DDSURFACEDESC desc{};
  desc.dwSize = sizeof desc;
  if (IDirectDrawSurface2_Lock(surface, nullptr, &desc, DDLOCK_WAIT, nullptr) != DD_OK) return false;

  flic.lpDDS = surface;
  const auto &format = desc.ddpfPixelFormat;
  unsigned flags = 0;
  if (format.dwRGBBitCount == 16 && format.dwBBitMask == 0x001f) {
    if (format.dwRBitMask == 0xf800 && format.dwGBitMask == 0x07e0) flags = BINKSURFACE565;
    if (format.dwRBitMask == 0x7c00 && format.dwGBitMask == 0x03e0) flags = BINKSURFACE555;
  }
  BinkDoFrame(flic.BinkHandle);
  const bool copied = ja2n_bink_copy_to_buffer_clamped(flic.BinkHandle, desc.lpSurface,
      desc.lPitch, desc.dwWidth, desc.dwHeight, flic.uiLeft, flic.uiTop, flags) != 0;
  IDirectDrawSurface2_Unlock(surface, desc.lpSurface);
  if (copied) InvalidateScreen();
  return true;
}

} // namespace

void BinkInitialize(HWND hWindow, UINT32, UINT32 height) {
  window = hWindow;
  screen_height = height;
  ja2n_bink_set_audio_backend(&backend);
}

BINKFLIC *BinkPlayFlic(const CHAR8 *filename, UINT32 left, UINT32 top, UINT32 flags) {
  for (auto &slot : slots) {
    auto &flic = slot.flic;
    if (flic.uiFlags & BINK_FLIC_OPEN) continue;
    const auto handle = open_vfs(filename);
    if (!handle) return nullptr;
    flic.cFilename = filename;
    flic.BinkHandle = handle;
    flic.hWindow = window;
    flic.uiLeft = left;
    flic.uiTop = top;
    if (flags & BINK_FLIC_CENTER_VERTICAL)
      flic.uiTop = screen_height > handle->Height ? (screen_height - handle->Height) / 2 : 0;
    flic.uiFlags = BINK_FLIC_OPEN | BINK_FLIC_PLAYING |
                   (flags & (BINK_FLIC_LOOP | BINK_FLIC_AUTOCLOSE | BINK_FLIC_CENTER_VERTICAL));
    if (!(flags & BINK_FLIC_AUTOCLOSE)) flic.uiFlags |= BINK_FLIC_LOOP;
    return &flic;
  }
  return nullptr;
}

BOOLEAN BinkPollFlics(void) {
  BOOLEAN playing = FALSE;
  for (auto &slot : slots) {
    auto &flic = slot.flic;
    if (!(flic.uiFlags & BINK_FLIC_PLAYING)) continue;
    const auto handle = flic.BinkHandle;
    if (ja2n_bink_decode_failed(handle)) {
      BinkCloseFlic(&flic);
      continue;
    }
    if (BinkWait(handle)) {
      playing = TRUE;
      continue;
    }
    if (slot.last_frame_drawn) {
      if (!ja2n_bink_finish_audio(handle)) {
        playing = TRUE;
        continue;
      }
      if (!(flic.uiFlags & BINK_FLIC_LOOP)) {
        BinkCloseFlic(&flic);
        continue;
      }
      BinkGoto(handle, 0, 0);
      if (ja2n_bink_decode_failed(handle)) {
        BinkCloseFlic(&flic);
        continue;
      }
      slot.last_frame_drawn = false;
    }
    playing = TRUE;
    if (!draw_frame(flic)) continue;
    flic.uiFrame = handle->FrameNum;
    slot.last_frame_drawn = handle->FrameNum + 1 == handle->Frames;
    if (!slot.last_frame_drawn) BinkNextFrame(handle);
  }
  return playing;
}

void BinkCloseFlic(BINKFLIC *flic) {
  for (auto &slot : slots) {
    if (flic != &slot.flic) continue;
    BinkClose(flic->BinkHandle);
    slot = Slot{};
    return;
  }
}

void BinkShutdownVideo(void) {
  for (auto &slot : slots) BinkCloseFlic(&slot.flic);
}
