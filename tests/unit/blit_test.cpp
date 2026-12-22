// blit_test.cpp - differential gate for the native C ports of the vobject_blitters __asm
// blocks (the functions whose #else branch used to be JA2_ASM_UNPORTED no-ops). Synthetic
// ETRLE sprites are encoded from a random pixel matrix, blitted through the REAL exported
// functions, and compared pixel-exactly against reference implementations computed straight
// from the source matrix — an independent path that catches ETRLE decode errors, clip-window
// math errors and pixel-op errors alike. No game data needed.
// Encoding notes: runs never exceed 127 pixels; 16bpp literal payloads keep both bytes
// nonzero. The 8-bit clip sprites additionally embed non-canonical literal runs of 0x00
// data bytes strictly right of the outermost clip window — the asm skipped a finished
// line by byte-scanning to EOL and would desync on those, the port must skip run-aware.
#include "win_types.h"          // platform shim: __int64, RECT — must precede the engine headers
#include "vobject_blitters.h"
#include "himage.h"
#include "vobject.h"

#include <cstdio>
#include <cstring>
#include <vector>

static int fails = 0;
#define WIN_W 48
#define WIN_H 32
#define PITCH (WIN_W * 2)

// link-time definitions for engine externs the blit TU references (Assert machinery,
// color/shading helpers used by functions outside this test's scope)
void _FailMessage(const char *, unsigned int, const char *, const char *) {}
UINT16 Get16BPPColor(UINT32 v) { return (UINT16)v; }
UINT16 ShadeTable[65536];
UINT16 IntensityTable[65536];
UINT16 SCREEN_HEIGHT = WIN_H;
ClipRectangle::ClipRectangle() { cr.iLeft = cr.iTop = cr.iRight = cr.iBottom = 0; }
void ClipRectangle::SetRect(SGPRect const& r) { cr = r; }
ClipRectangle::ClipType ClipRectangle::Clip(int&, int&, unsigned int&, unsigned int&) { return NoClip; }
extern "C" void ja2_asm_unported(const char *func, const char *file, int line)
{
	printf("FAIL: ja2_asm_unported hit by %s (%s:%d) — blitter without native port\n", func, file, line);
	fails++;
}
UINT16 SCREEN_WIDTH = WIN_W;
#include "sgp_logger.h"
#include "vfs/Tools/vfs_hp_timer.h"
#include "vfs/Tools/vfs_log.h"

namespace vfs {
HPTimer::HPTimer() {}
HPTimer::~HPTimer() {}
Aspects::Mutex::~Mutex() {}
Log::~Log() {}
int Log::Reserve() { return 1; }
int Log::Release() { return 0; }
int Log::RefCount() { return 1; }
Log& Log::operator<<(char const*) { return *this; }
Log& Log::operator<<(String const&) { return *this; }
String::String(const char*) {}
String::size_t String::length() const { return 0; }
}
namespace sgp {
Logger::Logger() {}
Logger::~Logger() {}
Logger& Logger::instance() { static Logger l; return l; }
Logger::LogInstance Logger::logger(Logger_ID) { static Logger::LogData ld; return Logger::LogInstance(&ld); }
template <> Logger::LogInstance& Logger::LogInstance::operator<< <_endl>(_endl const&) { return *this; }
template <> Logger::LogInstance& Logger::LogInstance::operator<< <_lock>(_lock const&) { return *this; }
template <> Logger::LogInstance& Logger::LogInstance::operator<< <_flush>(_flush const&) { return *this; }
}
#include "vsurface.h"
SurfaceData::tID SurfaceData::GetSurfaceID(BYTE*) { return 0; }
BYTE* SurfaceData::SetApplicationData(BYTE*) { return 0; }
void SurfaceData::ReleaseApplicationData(BYTE*) {}
ClipRectangle* SurfaceData::GetClipRectangle(BYTE*) { return nullptr; }
#include "vfs/Core/vfs_string.h"
std::wostream& operator<<(std::wostream& out, vfs::String const&) { return out; }
std::wostream& operator<<(std::wostream& out, vfs::String::str_t const&) { return out; }
std::wostream& operator<<(std::wostream& out, const vfs::String::char_t*) { return out; }

// deterministic PRNG (independent of the engine's)
static unsigned long long t_rng = 0x123456789abcdefULL;
static unsigned t_rand(unsigned n) { t_rng = t_rng * 6364136223846793005ULL + 1442695040888963407ULL; return (unsigned)((t_rng >> 33) % n); }

struct Sprite
{
	unsigned w, h;
	std::vector<unsigned> px;              // 0 = transparent, else pixel byte / 16-bit value
	std::vector<unsigned char> etrle;
};

// zeroFromX: transparent pixels at x >= zeroFromX are encoded as literal runs of 0x00 data
// bytes instead of transparent runs (non-canonical on purpose — pins the run-aware EOL skip).
static void encodeLine8(const Sprite &s, unsigned y, std::vector<unsigned char> &out, int zeroFromX)
{
	unsigned x = 0;
	while (x < s.w)
	{
		bool trans = (s.px[y * s.w + x] == 0);
		bool zeroLit = trans && (int)x >= zeroFromX;
		unsigned run = 1;
		while (x + run < s.w && run < 127 && (s.px[y * s.w + x + run] == 0) == trans
		       && zeroLit == ((s.px[y * s.w + x + run] == 0) && (int)(x + run) >= zeroFromX)) run++;
		if (!trans)
		{
			out.push_back((unsigned char)run);
			for (unsigned i = 0; i < run; i++) out.push_back((unsigned char)s.px[y * s.w + x + i]); // != 0 by construction
		}
		else if (zeroLit)
		{
			out.push_back((unsigned char)run);
			for (unsigned i = 0; i < run; i++) out.push_back(0);
		}
		else out.push_back((unsigned char)(0x80 | run));
		x += run;
	}
	out.push_back(0);
}

static Sprite makeSprite8(unsigned w, unsigned h, int zeroFromX)
{
	Sprite s; s.w = w; s.h = h; s.px.resize(w * h);
	for (unsigned i = 0; i < w * h; i++)
		s.px[i] = (t_rand(100) < 35) ? 0 : (1 + t_rand(255));
	for (unsigned y = 0; y < h; y++) { s.px[y * w] = 1 + t_rand(255); s.px[y * w + w - 1] = 1 + t_rand(255); }
	for (unsigned x = 0; x < w; x++) { s.px[x] = 1 + t_rand(255); s.px[(h - 1) * w + x] = 1 + t_rand(255); }
	for (unsigned y = 0; y < h; y++) encodeLine8(s, y, s.etrle, zeroFromX);
	return s;
}

// 16bpp literals keep both bytes nonzero (byte-scan variants would trip on 0 data bytes)
static Sprite makeSprite16(unsigned w, unsigned h)
{
	Sprite s; s.w = w; s.h = h; s.px.resize(w * h);
	for (unsigned i = 0; i < w * h; i++)
		s.px[i] = (t_rand(100) < 35) ? 0 : (((1 + t_rand(255)) << 8) | (1 + t_rand(255)));
	for (unsigned y = 0; y < h; y++) { s.px[y * w] = 0x0303; s.px[y * w + w - 1] = 0x0303; }
	for (unsigned x = 0; x < w; x++) { s.px[x] = 0x0303; s.px[(h - 1) * w + x] = 0x0303; }
	for (unsigned y = 0; y < h; y++)
	{
		unsigned x = 0;
		while (x < w)
		{
			bool trans = (s.px[y * s.w + x] == 0);
			unsigned run = 1;
			while (x + run < w && run < 127 && (s.px[y * s.w + x + run] == 0) == trans) run++;
			if (trans) s.etrle.push_back((unsigned char)(0x80 | run));
			else
			{
				s.etrle.push_back((unsigned char)run);
				for (unsigned i = 0; i < run; i++) { s.etrle.push_back(s.px[y * s.w + x + i] & 0xFF); s.etrle.push_back((s.px[y * s.w + x + i] >> 8) & 0xFF); }
			}
			x += run;
		}
		s.etrle.push_back(0);
	}
	return s;
}

// ---- fixture: one SGPVObject with a single sub-object (usIndex 0) ----
static UINT16 g_pal16[256];
static UINT8 g_shade8[256];       // pShade8 table of the 8-bit destination blitters
struct Fixture
{
	SGPVObject vo;
	ETRLEObject etrle;
	SixteenBPPObjectInfo info16;
	UINT16 shades[HVOBJECT_SHADE_TABLES][256];

	Fixture(const Sprite &s, bool is16)
	{
		memset(&vo, 0, sizeof(vo));
		vo.pPixData = (PTR)s.etrle.data();
		vo.uiSizePixData = (UINT32)s.etrle.size();
		vo.ubBitDepth = is16 ? 16 : 8;
		vo.pETRLEObject = &etrle;
		vo.p16BPPObject = &info16;
		memset(&etrle, 0, sizeof(etrle));
		etrle.uiDataOffset = 0;
		etrle.uiDataLength = (UINT32)s.etrle.size();
		etrle.usWidth = (UINT16)s.w;
		etrle.usHeight = (UINT16)s.h;
		memset(&info16, 0, sizeof(info16));
		info16.p16BPPData = (UINT16 *)s.etrle.data();
		info16.usWidth = (UINT16)s.w;
		info16.usHeight = (UINT16)s.h;
		for (int i = 0; i < 256; i++)
		{
			unsigned r = t_rand(32), g = t_rand(64), b = t_rand(32);
			g_pal16[i] = (UINT16)((r << 11) | (g << 5) | b);
			if (g_pal16[i] == 0) g_pal16[i] = 0x0808;   // keep palette entries nonzero-ish
		}
		vo.pShadeCurrent = g_pal16;
		vo.pShade8 = g_shade8;
	}
};

// clip-window math replicated from the shared C prologues (original engine code)
static void windowOf(const Sprite &s, int iX, int iY, const SGPRect *clip,
                     int &LeftSkip, int &RightSkip, int &TopSkip, int &BottomSkip)
{
	int ClipX1, ClipY1, ClipX2, ClipY2;
	if (clip) { ClipX1 = clip->iLeft; ClipY1 = clip->iTop; ClipX2 = clip->iRight; ClipY2 = clip->iBottom; }
	else { ClipX1 = 0; ClipY1 = 0; ClipX2 = WIN_W; ClipY2 = WIN_H; }
	int w = (int)s.w, h = (int)s.h;
	LeftSkip = (ClipX1 - (ClipX1 < iX ? ClipX1 : iX)); if (LeftSkip > w) LeftSkip = w;
	RightSkip = ((ClipX2 > iX + w ? ClipX2 : iX + w) - ClipX2); if (RightSkip > w) RightSkip = w;
	TopSkip = (ClipY1 - (ClipY1 < iY ? ClipY1 : iY)); if (TopSkip > h) TopSkip = h;
	BottomSkip = ((ClipY2 > iY + h ? ClipY2 : iY + h) - ClipY2); if (BottomSkip > h) BottomSkip = h;
}

struct Bufs
{
	alignas(4) UINT16 dst[WIN_H][WIN_W];   // word alignment pins the edi&2 parity the pixelate asm relies on
	alignas(4) UINT8 dst8[WIN_H][WIN_W];   // 8-bit destination of the A-D1f 8bpp blitter family
	UINT16 z[WIN_H][WIN_W];
	void clear(UINT16 zval)
	{
		// mixed z pattern (0..255, straddling zval) so z-test/branch coverage is real:
		// refs read *z, so any ported z-test divergence shows up as a diff
		for (unsigned y = 0; y < WIN_H; y++) for (unsigned x = 0; x < WIN_W; x++)
		{ dst[y][x] = 0; dst8[y][x] = (UINT8)((y * 5 + x * 3 + 1) & 0xFF); z[y][x] = (UINT16)((y * 7 + x * 11) & 0xFF); }
	}
	bool operator==(const Bufs &o) const { return !memcmp(dst, o.dst, sizeof(dst)) && !memcmp(dst8, o.dst8, sizeof(dst8)) && !memcmp(z, o.z, sizeof(z)); }
	void diffAt(const Bufs &o, int &dx, int &dy) const
	{
		for (int y = 0; y < WIN_H; y++) for (int x = 0; x < WIN_W; x++)
			if (dst[y][x] != o.dst[y][x] || dst8[y][x] != o.dst8[y][x] || z[y][x] != o.z[y][x]) { dx = x; dy = y; return; }
		dx = dy = -1;
	}
};

// reference ops (semantics of the asm blocks, applied directly to the source matrix)
static unsigned refBlend(unsigned srcPal16, unsigned dst16)
{
	return (((srcPal16 >> 1) & 0x3def) + ((dst16 >> 1) & 0x3def)) & 0xFFFF;
}

enum Op { OP_COPY16, OP_Z16, OP_TL8, OP_TLZ8, OP_TLZNB8,
          OP_SHADOW_Z, OP_SHADOW_ZNB, OP_COLOR_ZNB, OP_TRANSSHADOW_Z, OP_PIX_Z, OP_PIX_ZNB,
          OP_COPY8, OP_TRANS8, OP_TRANSZ8, OP_TRANSZNB8,
          OP_MONO8, OP_PIX8, OP_PIXNB8, OP_SHADOWZ8, OP_SHADOWZNB8, OP_TRANSSHADOW8, OP_TRANSSHADOWNB8,
          OP_COLOR8, OP_SHADOW8,
          OP_PIXCLIP_Z, OP_PIXCLIP_ZNB, OP_BELOW_ZNB,
          OP_PAL16, OP_MIRROR16, OP_MONO16, OP_SHADOW16, OP_OUTLINE_Z, OP_OUTLINE_ZNB,
          OP_OUTLINE_PIX, OP_OUTLINE_PIXCLIP, OP_INTENSITY_Z, OP_INTENSITY_ZNB, OP_INTENSITY };

static UINT16 g_color;   // flat colour handed to the TransZNBColor blitter and its reference
static UINT8 g_color8;   // 8-bit flat colour of the 8-bit-destination TransZNBColor blitters
static UINT8 g_monoFg, g_monoBg;   // MonoShadow template colours (bg==0 keeps the destination)
static UINT16 g_outlineColor; static bool g_outline;   // Outline family (fDoOutline + s16BPPColor)

static void refBlit(Bufs &b, const Sprite &s, const Fixture &fx, bool is16, Op op,
                    int iX, int iY, UINT16 zval, const SGPRect *clip)
{
	int LS, RS, TS, BS;
	windowOf(s, iX, iY, clip, LS, RS, TS, BS);
	for (int y = TS; y < (int)s.h - BS; y++)
	{
		int dy = iY + y;
		if (dy < 0 || dy >= WIN_H) continue;
		for (int x = LS; x < (int)s.w - RS; x++)
		{
			int dx = iX + x;
			// TransMirror writes each row right-to-left: source x lands at the mirrored column
			if (op == OP_MIRROR16) dx = iX + (int)s.w - 1 - x;
			if (dx < 0 || dx >= WIN_W) continue;
			unsigned px = s.px[y * s.w + x];
			// OP_COPY8 writes 0 over transparent pixels; OP_MONO8 writes bg over them (the
			// asm fills transparent runs with ubBackground when it is nonzero)
			if (px == 0 && op != OP_COPY8 && op != OP_MONO8 && op != OP_MONO16) continue;
			UINT16 *d = &b.dst[dy][dx], *z = &b.z[dy][dx];
			switch (op)
			{
			case OP_COPY16: *d = (UINT16)px; break;
			case OP_Z16:    if (*z <= zval) { *z = zval; *d = (UINT16)px; } break;
			case OP_TL8:    *d = (UINT16)refBlend(g_pal16[px], *d); break;
			case OP_TLZ8:   if (*z <= zval) { *z = zval; *d = (UINT16)refBlend(g_pal16[px], *d); } break;
			case OP_TLZNB8: if (*z <= zval) { *d = (UINT16)refBlend(g_pal16[px], *d); } break;
			case OP_SHADOW_Z:      if (*z < zval) { *d = ShadeTable[*d]; *z = zval; } break;
			case OP_SHADOW_ZNB:    if (*z < zval) { *d = ShadeTable[*d]; } break;
			case OP_COLOR_ZNB:     *d = (*z <= zval) ? g_pal16[px] : g_color; break;
			case OP_TRANSSHADOW_Z: if (*z < zval) { *z = zval; *d = (px == 254) ? ShadeTable[*d] : g_pal16[px]; } break;
			// pixelate: only every other pixel lands, phase alternating per row (dest-parity == row-parity)
			case OP_PIX_Z:         if (((dx & 1) == (dy & 1)) && *z <= zval) { *z = zval; *d = g_pal16[px]; } break;
			case OP_PIX_ZNB:       if (((dx & 1) == (dy & 1)) && *z <= zval) { *d = g_pal16[px]; } break;
			// 8-bit destination family (A-D1f): dest byte = pShade8[index], z is 16-bit
			case OP_COPY8:    b.dst8[dy][dx] = (UINT8)px; break;
			case OP_TRANS8:   b.dst8[dy][dx] = g_shade8[px]; break;
			case OP_TRANSZ8:  if (*z <= zval) { *z = zval; b.dst8[dy][dx] = g_shade8[px]; } break;
			case OP_TRANSZNB8: if (*z <= zval) b.dst8[dy][dx] = g_shade8[px]; break;
			// A-D1f tranche 2 (8-bit destination): mono template, pixelate dest parity,
			// z-shadow family (strict z < pass), 254 shadow marker, flat colour
			case OP_MONO8:  b.dst8[dy][dx] = (px == 1) ? 0 : (px != 0 ? g_monoFg : (g_monoBg ? g_monoBg : b.dst8[dy][dx])); break;
			// pixelate 8bpp: a pixel lands when bit 1 of its absolute destination address equals
			// the row phase; the clip asm anchors the phase at the unclipped top and toggles it
			// only per blitted line, so the phase here is dy - TopSkip, not dy
			case OP_PIX8:    if ((((uintptr_t)&b.dst8[dy][dx] >> 1) & 1) == (unsigned)((dy - TS) & 1) && *z <= zval) { *z = zval; b.dst8[dy][dx] = g_shade8[px]; } break;
			case OP_PIXNB8:  if ((((uintptr_t)&b.dst8[dy][dx] >> 1) & 1) == (unsigned)((dy - TS) & 1) && *z <= zval) b.dst8[dy][dx] = g_shade8[px]; break;
			case OP_SHADOWZ8:     if (*z < zval) { *z = zval; b.dst8[dy][dx] = g_shade8[b.dst8[dy][dx]]; } break;
			case OP_SHADOWZNB8:   if (*z < zval) b.dst8[dy][dx] = g_shade8[b.dst8[dy][dx]]; break;
			case OP_TRANSSHADOW8:   if (*z < zval) { *z = zval; if (px != 254) b.dst8[dy][dx] = g_shade8[px]; } break;
			case OP_TRANSSHADOWNB8: if (*z < zval) { if (px != 254) b.dst8[dy][dx] = g_shade8[px]; } break;
			case OP_COLOR8:   b.dst8[dy][dx] = (*z <= zval) ? g_shade8[px] : g_shade8[g_color8]; break;
			// z-less Shadow: unconditional pShade8 mapping of the destination byte
			case OP_SHADOW8:  b.dst8[dy][dx] = g_shade8[b.dst8[dy][dx]]; break;
			// 16-bit destination clip family (A-D1f tranche 3): the clip pixelate asm gates on
			// bit 1 of the destination address against a phase anchored at the unclipped top
			// (dy - TopSkip = iTempY + blitted row); the below-or-equal 254 shadow lands only
			// on a strict z pass, an exactly-equal z drops the pixel entirely
			case OP_PIXCLIP_Z:   if ((((uintptr_t)d >> 1) & 1) == (unsigned)((dy - TS) & 1) && *z <= zval) { *z = zval; *d = g_pal16[px]; } break;
			case OP_PIXCLIP_ZNB: if ((((uintptr_t)d >> 1) & 1) == (unsigned)((dy - TS) & 1) && *z <= zval) *d = g_pal16[px]; break;
			case OP_BELOW_ZNB:   if (*z <= zval) { if (px != 254) *d = g_pal16[px]; else if (*z < zval) *d = ShadeTable[*d]; } break;
			// A-D1f tranche 4 (16bpp tranche 2): plain opaque palette write (Mask) and the
			// mirrored variant, the 16-bit mono template (any index >= 1 writes black — the
			// asm's jb quirk makes the foreground write dead code), the plain 16-bit shadow
			// darken (OutlineShadowClip darkens under 254 too), the outline family (254 ->
			// g_outlineColor, the z write stores (zval & 0xff00) | px — the asm's al-clobber
			// quirk) and the IntensityTable darkening family (strict z < pass)
			case OP_PAL16:    *d = g_pal16[px]; break;
			case OP_MIRROR16: *d = g_pal16[px]; break;
			case OP_MONO16:   *d = (px != 0) ? 0 : (g_monoBg ? g_monoBg : *d); break;
			case OP_SHADOW16: *d = ShadeTable[*d]; break;
			case OP_OUTLINE_Z:   if (*z <= zval) { if (px == 254) { if (g_outline) *d = g_outlineColor; } else { *z = (UINT16)((zval & 0xff00) | px); *d = g_pal16[px]; } } break;
			case OP_OUTLINE_ZNB: if (*z <= zval) { if (px == 254) { if (g_outline) *d = g_outlineColor; } else *d = g_pal16[px]; } break;
			// outline obscured-pixelate: the unclipped variant needs strictly z < zval to be
			// visible (jbe-obscured) and never writes z in the pixel loop; the clip variant
			// is z <= zval visible and overwrites z with the clobbered value; both let an
			// obscured pixel through when address bit 1 matches the row phase, and only the
			// even-phase obscured path pre-writes z = zval
			case OP_OUTLINE_PIX:
				if (*z < zval) { *z = zval; if (px == 254) { if (g_outline) *d = g_outlineColor; } else *d = g_pal16[px]; }
				else if ((((uintptr_t)d >> 1) & 1) == (unsigned)(dy & 1))
				{ if (!(dy & 1)) *z = zval; if (px == 254) { if (g_outline) *d = g_outlineColor; } else *d = g_pal16[px]; }
				break;
			case OP_OUTLINE_PIXCLIP:
				if (*z <= zval) { *z = zval; if (px == 254) { if (g_outline) *d = g_outlineColor; } else { *z = (UINT16)((zval & 0xff00) | px); *d = g_pal16[px]; } }
				else if ((((uintptr_t)d >> 1) & 1) == (unsigned)((dy - TS) & 1))
				{ if (!((dy - TS) & 1)) *z = zval; if (px == 254) { if (g_outline) *d = g_outlineColor; } else { *z = (UINT16)((zval & 0xff00) | px); *d = g_pal16[px]; } }
				break;
			case OP_INTENSITY_Z:   if (*z < zval) { *z = zval; *d = IntensityTable[*d]; } break;
			case OP_INTENSITY_ZNB: if (*z < zval) *d = IntensityTable[*d]; break;
			case OP_INTENSITY:     *d = IntensityTable[*d]; break;
			}
		}
	}
}

static void runCase(const char *name, void (*fn)(Bufs &, Sprite &, Fixture &, int, int, UINT16, const SGPRect *),
                    Sprite &s, Fixture &fx, bool is16, Op op, int iX, int iY, UINT16 zval, const SGPRect *clip)
{
	Bufs got, want;
	got.clear(zval); want.clear(zval);
	fn(got, s, fx, iX, iY, zval, clip);
	refBlit(want, s, fx, is16, op, iX, iY, zval, clip);
	if (!(got == want))
	{
		int dx, dy; got.diffAt(want, dx, dy);
		printf("FAIL %s at (%d,%d) sprite %ux%u zval %u: first diff at %d,%d (got dst8=%02x dst=%04x z=%04x want dst8=%02x dst=%04x z=%04x)\n",
		       name, iX, iY, s.w, s.h, zval, dx, dy,
		       dx >= 0 ? got.dst8[dy][dx] : 0, dx >= 0 ? got.dst[dy][dx] : 0, dx >= 0 ? got.z[dy][dx] : 0,
		       dx >= 0 ? want.dst8[dy][dx] : 0, dx >= 0 ? want.dst[dy][dx] : 0, dx >= 0 ? want.z[dy][dx] : 0);
		fails++;
	}
}

// ---- wrappers per exported function ----
static void f_transzclip16(Bufs &b, Sprite &s, Fixture &fx, int x, int y, UINT16 zval, const SGPRect *c)
{ Blt16BPPDataTo16BPPBufferTransZClip(&b.dst[0][0], PITCH, &b.z[0][0], zval, &fx.vo, x, y, 0, (SGPRect *)c); }
static void f_transparentclip16(Bufs &b, Sprite &s, Fixture &fx, int x, int y, UINT16 zval, const SGPRect *c)
{ Blt16BPPDataTo16BPPBufferTransparentClip(&b.dst[0][0], PITCH, &fx.vo, x, y, 0, (SGPRect *)c); }
static void f_transztranslucent(Bufs &b, Sprite &s, Fixture &fx, int x, int y, UINT16 zval, const SGPRect *)
{ Blt8BPPDataTo16BPPBufferTransZTranslucent(&b.dst[0][0], PITCH, &b.z[0][0], zval, &fx.vo, x, y, 0); }
static void f_transznbtranslucent(Bufs &b, Sprite &s, Fixture &fx, int x, int y, UINT16 zval, const SGPRect *)
{ Blt8BPPDataTo16BPPBufferTransZNBTranslucent(&b.dst[0][0], PITCH, &b.z[0][0], zval, &fx.vo, x, y, 0); }
static void f_transzcliptranslucent(Bufs &b, Sprite &s, Fixture &fx, int x, int y, UINT16 zval, const SGPRect *c)
{ Blt8BPPDataTo16BPPBufferTransZClipTranslucent(&b.dst[0][0], PITCH, &b.z[0][0], zval, &fx.vo, x, y, 0, (SGPRect *)c); }
static void f_transznbcliptranslucent(Bufs &b, Sprite &s, Fixture &fx, int x, int y, UINT16 zval, const SGPRect *c)
{ Blt8BPPDataTo16BPPBufferTransZNBClipTranslucent(&b.dst[0][0], PITCH, &b.z[0][0], zval, &fx.vo, x, y, 0, (SGPRect *)c); }
static void f_shadowz(Bufs &b, Sprite &s, Fixture &fx, int x, int y, UINT16 zval, const SGPRect *)
{ Blt8BPPDataTo16BPPBufferShadowZ(&b.dst[0][0], PITCH, &b.z[0][0], zval, &fx.vo, x, y, 0); }
static void f_shadowznb(Bufs &b, Sprite &s, Fixture &fx, int x, int y, UINT16 zval, const SGPRect *)
{ Blt8BPPDataTo16BPPBufferShadowZNB(&b.dst[0][0], PITCH, &b.z[0][0], zval, &fx.vo, x, y, 0); }
static void f_shadowzclip(Bufs &b, Sprite &s, Fixture &fx, int x, int y, UINT16 zval, const SGPRect *c)
{ Blt8BPPDataTo16BPPBufferShadowZClip(&b.dst[0][0], PITCH, &b.z[0][0], zval, &fx.vo, x, y, 0, (SGPRect *)c); }
static void f_shadowznbclip(Bufs &b, Sprite &s, Fixture &fx, int x, int y, UINT16 zval, const SGPRect *c)
{ Blt8BPPDataTo16BPPBufferShadowZNBClip(&b.dst[0][0], PITCH, &b.z[0][0], zval, &fx.vo, x, y, 0, (SGPRect *)c); }
static void f_transznbcolor(Bufs &b, Sprite &s, Fixture &fx, int x, int y, UINT16 zval, const SGPRect *)
{ g_color = (UINT16)(0x8000u | zval); Blt8BPPDataTo16BPPBufferTransZNBColor(&b.dst[0][0], PITCH, &b.z[0][0], zval, &fx.vo, x, y, 0, g_color); }
static void f_transshadowz(Bufs &b, Sprite &s, Fixture &fx, int x, int y, UINT16 zval, const SGPRect *)
{ Blt8BPPDataTo16BPPBufferTransShadowZ(&b.dst[0][0], PITCH, &b.z[0][0], zval, &fx.vo, x, y, 0, g_pal16); }
static void f_transzpixelate(Bufs &b, Sprite &s, Fixture &fx, int x, int y, UINT16 zval, const SGPRect *)
{ Blt8BPPDataTo16BPPBufferTransZPixelate(&b.dst[0][0], PITCH, &b.z[0][0], zval, &fx.vo, x, y, 0); }
static void f_transznbpixelate(Bufs &b, Sprite &s, Fixture &fx, int x, int y, UINT16 zval, const SGPRect *)
{ Blt8BPPDataTo16BPPBufferTransZNBPixelate(&b.dst[0][0], PITCH, &b.z[0][0], zval, &fx.vo, x, y, 0); }

// ---- A-D1f tranche 1: 8-bit destination family (dest byte = pShade8[index], 16-bit z) ----
static void f_buf8(Bufs &b, Sprite &s, Fixture &fx, int x, int y, UINT16, const SGPRect *)
{ Blt8BPPDataTo8BPPBuffer(b.dst8[0], WIN_W, &fx.vo, x, y, 0); }
static void f_transparent8(Bufs &b, Sprite &s, Fixture &fx, int x, int y, UINT16, const SGPRect *)
{ Blt8BPPDataTo8BPPBufferTransparent((UINT16 *)b.dst8, WIN_W, &fx.vo, x, y, 0); }
static void f_transz8(Bufs &b, Sprite &s, Fixture &fx, int x, int y, UINT16 zval, const SGPRect *)
{ Blt8BPPDataTo8BPPBufferTransZ((UINT16 *)b.dst8, WIN_W, &b.z[0][0], zval, &fx.vo, x, y, 0); }
static void f_transznb8(Bufs &b, Sprite &s, Fixture &fx, int x, int y, UINT16 zval, const SGPRect *)
{ Blt8BPPDataTo8BPPBufferTransZNB((UINT16 *)b.dst8, WIN_W, &b.z[0][0], zval, &fx.vo, x, y, 0); }
static void f_transzincclip8(Bufs &b, Sprite &s, Fixture &fx, int x, int y, UINT16 zval, const SGPRect *c)
{ Blt8BPPDataTo8BPPBufferTransZIncClip((UINT16 *)b.dst8, WIN_W, &b.z[0][0], zval, &fx.vo, x, y, 0, (SGPRect *)c); }
static void f_transparentclip8(Bufs &b, Sprite &s, Fixture &fx, int x, int y, UINT16, const SGPRect *c)
{ Blt8BPPDataTo8BPPBufferTransparentClip((UINT16 *)b.dst8, WIN_W, &fx.vo, x, y, 0, (SGPRect *)c); }
static void f_transzclip8(Bufs &b, Sprite &s, Fixture &fx, int x, int y, UINT16 zval, const SGPRect *c)
{ Blt8BPPDataTo8BPPBufferTransZClip((UINT16 *)b.dst8, WIN_W, &b.z[0][0], zval, &fx.vo, x, y, 0, (SGPRect *)c); }
static void f_transznbclip8(Bufs &b, Sprite &s, Fixture &fx, int x, int y, UINT16 zval, const SGPRect *c)
{ Blt8BPPDataTo8BPPBufferTransZNBClip((UINT16 *)b.dst8, WIN_W, &b.z[0][0], zval, &fx.vo, x, y, 0, (SGPRect *)c); }

// ---- A-D1f tranche 2: 8-bit destination pixelate/shadow/mono family ----
static void f_monoshadow8(Bufs &b, Sprite &s, Fixture &fx, int x, int y, UINT16 zval, const SGPRect *)
{ Blt8BPPDataTo8BPPBufferMonoShadow((UINT16 *)b.dst8, WIN_W, &b.z[0][0], zval, &fx.vo, x, y, 0, g_monoFg, g_monoBg); }
static void f_monoshadowclip8(Bufs &b, Sprite &s, Fixture &fx, int x, int y, UINT16, const SGPRect *c)
{ Blt8BPPDataTo8BPPBufferMonoShadowClip(b.dst8[0], WIN_W, &fx.vo, x, y, 0, (SGPRect *)c, g_monoFg, g_monoBg); }
static void f_transzpixelate8(Bufs &b, Sprite &s, Fixture &fx, int x, int y, UINT16 zval, const SGPRect *)
{ Blt8BPPDataTo8BPPBufferTransZPixelate((UINT16 *)b.dst8, WIN_W, &b.z[0][0], zval, &fx.vo, x, y, 0); }
static void f_transznbpixelate8(Bufs &b, Sprite &s, Fixture &fx, int x, int y, UINT16 zval, const SGPRect *)
{ Blt8BPPDataTo8BPPBufferTransZNBPixelate((UINT16 *)b.dst8, WIN_W, &b.z[0][0], zval, &fx.vo, x, y, 0); }
static void f_transzclippixelate8(Bufs &b, Sprite &s, Fixture &fx, int x, int y, UINT16 zval, const SGPRect *c)
{ Blt8BPPDataTo8BPPBufferTransZClipPixelate((UINT16 *)b.dst8, WIN_W, &b.z[0][0], zval, &fx.vo, x, y, 0, (SGPRect *)c); }
static void f_transznbclippixelate8(Bufs &b, Sprite &s, Fixture &fx, int x, int y, UINT16 zval, const SGPRect *c)
{ Blt8BPPDataTo8BPPBufferTransZNBClipPixelate((UINT16 *)b.dst8, WIN_W, &b.z[0][0], zval, &fx.vo, x, y, 0, (SGPRect *)c); }
static void f_transznbcolor8(Bufs &b, Sprite &s, Fixture &fx, int x, int y, UINT16 zval, const SGPRect *)
{ Blt8BPPDataTo8BPPBufferTransZNBColor((UINT16 *)b.dst8, WIN_W, &b.z[0][0], zval, &fx.vo, x, y, 0, g_color8); }
static void f_transznbclipcolor8(Bufs &b, Sprite &s, Fixture &fx, int x, int y, UINT16 zval, const SGPRect *c)
{ Blt8BPPDataTo8BPPBufferTransZNBClipColor((UINT16 *)b.dst8, WIN_W, &b.z[0][0], zval, &fx.vo, x, y, 0, (SGPRect *)c, g_color8); }
static void f_shadowz8(Bufs &b, Sprite &s, Fixture &fx, int x, int y, UINT16 zval, const SGPRect *)
{ Blt8BPPDataTo8BPPBufferShadowZ((UINT16 *)b.dst8, WIN_W, &b.z[0][0], zval, &fx.vo, x, y, 0); }
static void f_shadowznb8(Bufs &b, Sprite &s, Fixture &fx, int x, int y, UINT16 zval, const SGPRect *)
{ Blt8BPPDataTo8BPPBufferShadowZNB((UINT16 *)b.dst8, WIN_W, &b.z[0][0], zval, &fx.vo, x, y, 0); }
static void f_shadowzclip8(Bufs &b, Sprite &s, Fixture &fx, int x, int y, UINT16 zval, const SGPRect *c)
{ Blt8BPPDataTo8BPPBufferShadowZClip((UINT16 *)b.dst8, WIN_W, &b.z[0][0], zval, &fx.vo, x, y, 0, (SGPRect *)c); }
static void f_shadowznbclip8(Bufs &b, Sprite &s, Fixture &fx, int x, int y, UINT16 zval, const SGPRect *c)
{ Blt8BPPDataTo8BPPBufferShadowZNBClip((UINT16 *)b.dst8, WIN_W, &b.z[0][0], zval, &fx.vo, x, y, 0, (SGPRect *)c); }
static void f_transshadowz8(Bufs &b, Sprite &s, Fixture &fx, int x, int y, UINT16 zval, const SGPRect *)
{ Blt8BPPDataTo8BPPBufferTransShadowZ((UINT16 *)b.dst8, WIN_W, &b.z[0][0], zval, &fx.vo, x, y, 0, g_pal16); }
static void f_transshadowznb8(Bufs &b, Sprite &s, Fixture &fx, int x, int y, UINT16 zval, const SGPRect *)
{ Blt8BPPDataTo8BPPBufferTransShadowZNB((UINT16 *)b.dst8, WIN_W, &b.z[0][0], zval, &fx.vo, x, y, 0, g_pal16); }
static void f_transshadowzclip8(Bufs &b, Sprite &s, Fixture &fx, int x, int y, UINT16 zval, const SGPRect *c)
{ Blt8BPPDataTo8BPPBufferTransShadowZClip((UINT16 *)b.dst8, WIN_W, &b.z[0][0], zval, &fx.vo, x, y, 0, (SGPRect *)c, g_pal16); }
static void f_transshadowznbclip8(Bufs &b, Sprite &s, Fixture &fx, int x, int y, UINT16 zval, const SGPRect *c)
{ Blt8BPPDataTo8BPPBufferTransShadowZNBClip((UINT16 *)b.dst8, WIN_W, &b.z[0][0], zval, &fx.vo, x, y, 0, (SGPRect *)c, g_pal16); }
static void f_shadow8(Bufs &b, Sprite &s, Fixture &fx, int x, int y, UINT16, const SGPRect *)
{ Blt8BPPDataTo8BPPBufferShadow((UINT16 *)b.dst8, WIN_W, &fx.vo, x, y, 0); }
static void f_shadowclip8(Bufs &b, Sprite &s, Fixture &fx, int x, int y, UINT16, const SGPRect *c)
{ Blt8BPPDataTo8BPPBufferShadowClip((UINT16 *)b.dst8, WIN_W, &fx.vo, x, y, 0, (SGPRect *)c); }

// 16-bit destination clip family (A-D1f tranche 3)
static void f_transzclippixelate16(Bufs &b, Sprite &s, Fixture &fx, int x, int y, UINT16 zval, const SGPRect *c)
{ Blt8BPPDataTo16BPPBufferTransZClipPixelate(&b.dst[0][0], PITCH, &b.z[0][0], zval, &fx.vo, x, y, 0, (SGPRect *)c); }
static void f_transznbclippixelate16(Bufs &b, Sprite &s, Fixture &fx, int x, int y, UINT16 zval, const SGPRect *c)
{ Blt8BPPDataTo16BPPBufferTransZNBClipPixelate(&b.dst[0][0], PITCH, &b.z[0][0], zval, &fx.vo, x, y, 0, (SGPRect *)c); }
static void f_transshadowzclip16(Bufs &b, Sprite &s, Fixture &fx, int x, int y, UINT16 zval, const SGPRect *c)
{ Blt8BPPDataTo16BPPBufferTransShadowZClip(&b.dst[0][0], PITCH, &b.z[0][0], zval, &fx.vo, x, y, 0, (SGPRect *)c, g_pal16); }
static void f_belowshadowznbclip16(Bufs &b, Sprite &s, Fixture &fx, int x, int y, UINT16 zval, const SGPRect *c)
{ Blt8BPPDataTo16BPPBufferTransShadowBelowOrEqualZNBClip(&b.dst[0][0], PITCH, &b.z[0][0], zval, &fx.vo, x, y, 0, (SGPRect *)c, g_pal16); }

// ---- A-D1f tranche 4 (16bpp tranche 2): mask/mirror/mono/outline/intensity families ----
static void f_transznbclipcolor16(Bufs &b, Sprite &s, Fixture &fx, int x, int y, UINT16 zval, const SGPRect *c)
{ g_color = (UINT16)(0x8000u | zval); Blt8BPPDataTo16BPPBufferTransZNBClipColor(&b.dst[0][0], PITCH, &b.z[0][0], zval, &fx.vo, x, y, 0, (SGPRect *)c, g_color); }
static void f_mask16(Bufs &b, Sprite &s, Fixture &fx, int x, int y, UINT16, const SGPRect *)
{ Blt8BPPDataTo16BPPBufferMask(&b.dst[0][0], PITCH, &fx.vo, x, y, 0, &fx.vo, 0, 0, 0); }
static void f_transmirror16(Bufs &b, Sprite &s, Fixture &fx, int x, int y, UINT16, const SGPRect *)
{ Blt8BPPDataTo16BPPBufferTransMirror(&b.dst[0][0], PITCH, &fx.vo, x, y, 0); }
static void f_monoshadow16(Bufs &b, Sprite &s, Fixture &fx, int x, int y, UINT16, const SGPRect *)
{ Blt8BPPDataTo16BPPBufferMonoShadow(&b.dst[0][0], PITCH, &fx.vo, x, y, 0, (UINT16)g_monoFg, (UINT16)g_monoBg); }
static void f_outlinezclip16(Bufs &b, Sprite &s, Fixture &fx, int x, int y, UINT16 zval, const SGPRect *c)
{ Blt8BPPDataTo16BPPBufferOutlineZClip(&b.dst[0][0], PITCH, &b.z[0][0], zval, &fx.vo, x, y, 0, (INT16)g_outlineColor, g_outline, (SGPRect *)c); }
static void f_outlinepixobsclip16(Bufs &b, Sprite &s, Fixture &fx, int x, int y, UINT16 zval, const SGPRect *c)
{ Blt8BPPDataTo16BPPBufferOutlineZPixelateObscuredClip(&b.dst[0][0], PITCH, &b.z[0][0], zval, &fx.vo, x, y, 0, (INT16)g_outlineColor, g_outline, (SGPRect *)c); }
static void f_outlineshadowclip16(Bufs &b, Sprite &s, Fixture &fx, int x, int y, UINT16 zval, const SGPRect *c)
{ Blt8BPPDataTo16BPPBufferOutlineShadowClip(&b.dst[0][0], PITCH, &fx.vo, x, y, 0, (SGPRect *)c); }
static void f_outlinez16(Bufs &b, Sprite &s, Fixture &fx, int x, int y, UINT16 zval, const SGPRect *)
{ Blt8BPPDataTo16BPPBufferOutlineZ(&b.dst[0][0], PITCH, &b.z[0][0], zval, &fx.vo, x, y, 0, (INT16)g_outlineColor, g_outline); }
static void f_outlinepixobs16(Bufs &b, Sprite &s, Fixture &fx, int x, int y, UINT16 zval, const SGPRect *)
{ Blt8BPPDataTo16BPPBufferOutlineZPixelateObscured(&b.dst[0][0], PITCH, &b.z[0][0], zval, &fx.vo, x, y, 0, (INT16)g_outlineColor, g_outline); }
static void f_outlineznb16(Bufs &b, Sprite &s, Fixture &fx, int x, int y, UINT16 zval, const SGPRect *)
{ Blt8BPPDataTo16BPPBufferOutlineZNB(&b.dst[0][0], PITCH, &b.z[0][0], zval, &fx.vo, x, y, 0, (INT16)g_outlineColor, g_outline); }
static void f_intensityz16(Bufs &b, Sprite &s, Fixture &fx, int x, int y, UINT16 zval, const SGPRect *)
{ Blt8BPPDataTo16BPPBufferIntensityZ(&b.dst[0][0], PITCH, &b.z[0][0], zval, &fx.vo, x, y, 0); }
static void f_intensityzclip16(Bufs &b, Sprite &s, Fixture &fx, int x, int y, UINT16 zval, const SGPRect *c)
{ Blt8BPPDataTo16BPPBufferIntensityZClip(&b.dst[0][0], PITCH, &b.z[0][0], zval, &fx.vo, x, y, 0, (SGPRect *)c); }
static void f_intensityznb16(Bufs &b, Sprite &s, Fixture &fx, int x, int y, UINT16 zval, const SGPRect *)
{ Blt8BPPDataTo16BPPBufferIntensityZNB(&b.dst[0][0], PITCH, &b.z[0][0], zval, &fx.vo, x, y, 0); }
static void f_intensityznbclip16(Bufs &b, Sprite &s, Fixture &fx, int x, int y, UINT16 zval, const SGPRect *c)
{ Blt8BPPDataTo16BPPBufferIntensityZNBClip(&b.dst[0][0], PITCH, &b.z[0][0], zval, &fx.vo, x, y, 0, (SGPRect *)c); }
static void f_intensityclip16(Bufs &b, Sprite &s, Fixture &fx, int x, int y, UINT16, const SGPRect *c)
{ Blt8BPPDataTo16BPPBufferIntensityClip(&b.dst[0][0], PITCH, &fx.vo, x, y, 0, (SGPRect *)c); }
static void f_intensity16(Bufs &b, Sprite &s, Fixture &fx, int x, int y, UINT16, const SGPRect *)
{ Blt8BPPDataTo16BPPBufferIntensity(&b.dst[0][0], PITCH, &fx.vo, x, y, 0); }

static const SGPRect g_clips[] = {
	{ 0, 0, WIN_W, WIN_H },
	{ 4, 3, WIN_W - 6, WIN_H - 5 },
	{ 10, 0, 30, WIN_H },
	{ 0, 8, WIN_W, 24 },
};

static void testOverlappingBlits()
{
	const int sx = 3, sy = 4;
	const UINT16 trans = 0x1234;
	const int shifts[][2] = {
		{0, -1}, {0, 1}, {-1, 0}, {1, 0},
		{-1, -1}, {1, -1}, {-1, 1}, {1, 1},
	};
	const UINT32 sizes[][2] = {{13, 9}, {0, 9}, {13, 0}};
	std::vector<UINT16> initial16(WIN_W * WIN_H);
	std::vector<UINT8> initial8(WIN_W * WIN_H);
	for (int i = 0; i < WIN_W * WIN_H; ++i)
	{
		initial16[i] = i % 5 == 0 ? trans : (UINT16)(i * 37 + 1);
		initial8[i] = (UINT8)(i * 29 + 7);
	}

	for (const auto &shift : shifts)
	{
		const int dx = sx + shift[0], dy = sy + shift[1];
		for (const auto &size : sizes)
		{
			const UINT32 w = size[0], h = size[1];
			auto want16 = initial16, wantTrans = initial16, wantShadow = initial16;
			auto want8 = initial8;
			// Read both source and destination pixels from the untouched snapshot.
			for (UINT32 y = 0; y < h; ++y)
			{
				for (UINT32 x = 0; x < w; ++x)
				{
					const size_t src = (sy + y) * WIN_W + sx + x;
					const size_t dst = (dy + y) * WIN_W + dx + x;
					want16[dst] = initial16[src];
					want8[dst] = initial8[src];
					if (initial16[src] != trans)
					{
						wantTrans[dst] = initial16[src];
						wantShadow[dst] = ShadeTable[initial16[dst]];
					}
				}
			}

			auto check = [&](const char *name, BOOLEAN ok, bool matches)
			{
				if (ok && matches) return;
				printf("FAIL %s self-blit shift (%d,%d), size %ux%u: %s\n",
					name, shift[0], shift[1], w, h, ok ? "buffer differs" : "returned false");
				++fails;
			};

			auto got16 = initial16;
			BOOLEAN ok = Blt16BPPTo16BPP(got16.data(), PITCH, got16.data(), PITCH, dx, dy, sx, sy, w, h);
			check("Blt16BPPTo16BPP", ok, got16 == want16);

			got16 = initial16;
			ok = Blt16BPPTo16BPPTrans(got16.data(), PITCH, got16.data(), PITCH, dx, dy, sx, sy, w, h, trans);
			check("Blt16BPPTo16BPPTrans", ok, got16 == wantTrans);

			got16 = initial16;
			ok = Blt16BPPTo16BPPTransShadow(got16.data(), PITCH, got16.data(), PITCH, dx, dy, sx, sy, w, h, trans);
			check("Blt16BPPTo16BPPTransShadow", ok, got16 == wantShadow);

			auto got8 = initial8;
			ok = Blt8BPPTo8BPP(got8.data(), WIN_W, got8.data(), WIN_W, dx, dy, sx, sy, w, h);
			check("Blt8BPPTo8BPP", ok, got8 == want8);
		}
	}
}

int main()
{
	for (unsigned c = 0; c < 32; ++c)
		if ((c * 1053u >> 7) != c * 255u / 31u) ++fails;
	for (unsigned c = 0; c < 64; ++c)
		if ((c << 2) + (c * 49u >> 10) != c * 255u / 63u) ++fails;
	for (UINT16 key : {UINT16(0), UINT16(0x1234), UINT16(0xffff)})
		for (unsigned w = 0; w <= 33; ++w) {
			UINT16 src[40], dst[40], want[40];
			for (unsigned x = 0; x < 40; ++x) {
				src[x] = x % 3 ? (UINT16)(key ^ (x + 1)) : key;
				dst[x] = want[x] = (UINT16)(0xa000 + x);
				if (x < w && src[x] != key) want[x] = src[x];
			}
			if (!Blt16BPPTo16BPPTrans(dst, 80, src, 80, 0, 0, 0, 0, w, 1, key) ||
			    memcmp(dst, want, sizeof dst) != 0) ++fails;
		}
	// deterministic, non-trivial ShadeTable so shadow writes are data-dependent
	for (int i = 0; i < 65536; i++) ShadeTable[i] = (UINT16)((unsigned)i * 2654435761u >> 13);
	for (int i = 0; i < 65536; i++) IntensityTable[i] = (UINT16)((unsigned)i * 2246822519u >> 11);
	for (int i = 0; i < 256; i++) g_shade8[i] = (UINT8)((unsigned)i * 53 + 11);
	testOverlappingBlits();
	const int N = 60;
	SGPRect noClip{ 0, 0, WIN_W, WIN_H };
	for (int i = 0; i < N; i++)
	{
		unsigned sw = 4 + t_rand(40), sh = 3 + t_rand(26);
		int px = (int)t_rand(WIN_W + 20) - 10, py = (int)t_rand(WIN_H + 16) - 8;
		UINT16 zv = (UINT16)t_rand(200);

		Sprite s16 = makeSprite16(sw, sh);
		Fixture fx16(s16, true);
		for (int c = 0; c < 4; c++)
		{
			runCase("Blt16BPPDataTo16BPPBufferTransZClip", f_transzclip16, s16, fx16, true, OP_Z16, px, py, zv, &g_clips[c]);
			runCase("Blt16BPPDataTo16BPPBufferTransparentClip", f_transparentclip16, s16, fx16, true, OP_COPY16, px, py, zv, &g_clips[c]);
		}

		Sprite s8 = makeSprite8(sw, sh, 1 << 30);
		Fixture fx8(s8, false);
		// simple-skeleton variants: prologue CHECKFs iTempX/iTempY >= 0 — keep in-window
		// (canonical sprite: its blitters blend literal pixels unconditionally)
		int qx = (int)t_rand(WIN_W - 2), qy = (int)t_rand(WIN_H - 2);
		while ((unsigned)(qx + sw) > WIN_W - 1 || (unsigned)(qy + sh) > WIN_H - 1) { if (qx) qx--; else qy--; }
		runCase("Blt8BPPDataTo16BPPBufferTransZTranslucent", f_transztranslucent, s8, fx8, false, OP_TLZ8, qx, qy, zv, &noClip);
		runCase("Blt8BPPDataTo16BPPBufferTransZNBTranslucent", f_transznbtranslucent, s8, fx8, false, OP_TLZNB8, qx, qy, zv, &noClip);
		// renderworld hot-path tranche: shadow (ShadeTable), flat-colour, 254-shadow, pixelate
		runCase("Blt8BPPDataTo16BPPBufferShadowZ", f_shadowz, s8, fx8, false, OP_SHADOW_Z, qx, qy, zv, &noClip);
		runCase("Blt8BPPDataTo16BPPBufferShadowZNB", f_shadowznb, s8, fx8, false, OP_SHADOW_ZNB, qx, qy, zv, &noClip);
		runCase("Blt8BPPDataTo16BPPBufferTransZNBColor", f_transznbcolor, s8, fx8, false, OP_COLOR_ZNB, qx, qy, zv, &noClip);
		runCase("Blt8BPPDataTo16BPPBufferTransShadowZ", f_transshadowz, s8, fx8, false, OP_TRANSSHADOW_Z, qx, qy, zv, &noClip);
		runCase("Blt8BPPDataTo16BPPBufferTransZPixelate", f_transzpixelate, s8, fx8, false, OP_PIX_Z, qx, qy, zv, &noClip);
		runCase("Blt8BPPDataTo16BPPBufferTransZNBPixelate", f_transznbpixelate, s8, fx8, false, OP_PIX_ZNB, qx, qy, zv, &noClip);
		// clip variants: zero-literal runs strictly right of the outermost window (screen x >= WIN_W)
		Sprite s8z = makeSprite8(sw, sh, WIN_W - px);
		Fixture fx8z(s8z, false);
		for (int c = 0; c < 4; c++)
		{
			runCase("Blt8BPPDataTo16BPPBufferTransZClipTranslucent", f_transzcliptranslucent, s8z, fx8z, false, OP_TLZ8, px, py, zv, &g_clips[c]);
			runCase("Blt8BPPDataTo16BPPBufferTransZNBClipTranslucent", f_transznbcliptranslucent, s8z, fx8z, false, OP_TLZNB8, px, py, zv, &g_clips[c]);
			runCase("Blt8BPPDataTo16BPPBufferShadowZClip", f_shadowzclip, s8z, fx8z, false, OP_SHADOW_Z, px, py, zv, &g_clips[c]);
			runCase("Blt8BPPDataTo16BPPBufferShadowZNBClip", f_shadowznbclip, s8z, fx8z, false, OP_SHADOW_ZNB, px, py, zv, &g_clips[c]);
		}

		// A-D1f tranche 1: 8-bit destination family (non-clip variants need fully in-window sprites)
		runCase("Blt8BPPDataTo8BPPBuffer", f_buf8, s8, fx8, false, OP_COPY8, qx, qy, zv, &noClip);
		runCase("Blt8BPPDataTo8BPPBufferTransparent", f_transparent8, s8, fx8, false, OP_TRANS8, qx, qy, zv, &noClip);
		runCase("Blt8BPPDataTo8BPPBufferTransZ", f_transz8, s8, fx8, false, OP_TRANSZ8, qx, qy, zv, &noClip);
		runCase("Blt8BPPDataTo8BPPBufferTransZNB", f_transznb8, s8, fx8, false, OP_TRANSZNB8, qx, qy, zv, &noClip);
		for (int c = 0; c < 4; c++)
		{
			runCase("Blt8BPPDataTo8BPPBufferTransZIncClip", f_transzincclip8, s8z, fx8z, false, OP_TRANSZ8, px, py, zv, &g_clips[c]);
			runCase("Blt8BPPDataTo8BPPBufferTransparentClip", f_transparentclip8, s8z, fx8z, false, OP_TRANS8, px, py, zv, &g_clips[c]);
			runCase("Blt8BPPDataTo8BPPBufferTransZClip", f_transzclip8, s8z, fx8z, false, OP_TRANSZ8, px, py, zv, &g_clips[c]);
			runCase("Blt8BPPDataTo8BPPBufferTransZNBClip", f_transznbclip8, s8z, fx8z, false, OP_TRANSZNB8, px, py, zv, &g_clips[c]);
		}

		// A-D1f tranche 2: 8-bit destination pixelate/shadow/mono family. s8m pins the marker
		// indices deterministically: 1 (mono black), 0 (mono background fill), 254 (shadow
		// marker) and a plain foreground pixel.
		g_monoFg = (UINT8)(0x40 + (i % 3) * 0x10);
		g_monoBg = (i & 1) ? (UINT8)0 : (UINT8)0x99;   // bg==0 exercises keep-destination
		g_color8 = (UINT8)(0xC0 ^ (zv & 0xFF));
		Sprite s8m = makeSprite8(sw, sh, 1 << 30);
		s8m.px[0] = 1;
		if (s8m.w > 3) { s8m.px[1] = 0; s8m.px[2] = 254; s8m.px[3] = 77; }
		s8m.etrle.clear();
		for (unsigned yy = 0; yy < s8m.h; yy++) encodeLine8(s8m, yy, s8m.etrle, 1 << 30);
		Fixture fx8m(s8m, false);
		runCase("Blt8BPPDataTo8BPPBufferMonoShadow", f_monoshadow8, s8m, fx8m, false, OP_MONO8, qx, qy, zv, &noClip);
		runCase("Blt8BPPDataTo8BPPBufferTransZPixelate", f_transzpixelate8, s8m, fx8m, false, OP_PIX8, qx, qy, zv, &noClip);
		runCase("Blt8BPPDataTo8BPPBufferTransZNBPixelate", f_transznbpixelate8, s8m, fx8m, false, OP_PIXNB8, qx, qy, zv, &noClip);
		runCase("Blt8BPPDataTo8BPPBufferTransZNBColor", f_transznbcolor8, s8m, fx8m, false, OP_COLOR8, qx, qy, zv, &noClip);
		runCase("Blt8BPPDataTo8BPPBufferShadowZ", f_shadowz8, s8m, fx8m, false, OP_SHADOWZ8, qx, qy, zv, &noClip);
		runCase("Blt8BPPDataTo8BPPBufferShadowZNB", f_shadowznb8, s8m, fx8m, false, OP_SHADOWZNB8, qx, qy, zv, &noClip);
		runCase("Blt8BPPDataTo8BPPBufferTransShadowZ", f_transshadowz8, s8m, fx8m, false, OP_TRANSSHADOW8, qx, qy, zv, &noClip);
		runCase("Blt8BPPDataTo8BPPBufferTransShadowZNB", f_transshadowznb8, s8m, fx8m, false, OP_TRANSSHADOWNB8, qx, qy, zv, &noClip);

		// clip variants on the zero-literal sprite with the same markers stamped in
		Sprite s8mz = s8z;
		s8mz.px[0] = 1;
		if (s8mz.w > 3) { s8mz.px[1] = 0; s8mz.px[2] = 254; s8mz.px[3] = 77; }
		s8mz.etrle.clear();
		for (unsigned yy = 0; yy < s8mz.h; yy++) encodeLine8(s8mz, yy, s8mz.etrle, WIN_W - px);
		Fixture fx8mz(s8mz, false);
		for (int c = 0; c < 4; c++)
		{
			runCase("Blt8BPPDataTo8BPPBufferMonoShadowClip", f_monoshadowclip8, s8mz, fx8mz, false, OP_MONO8, px, py, zv, &g_clips[c]);
			runCase("Blt8BPPDataTo8BPPBufferTransZClipPixelate", f_transzclippixelate8, s8mz, fx8mz, false, OP_PIX8, px, py, zv, &g_clips[c]);
			runCase("Blt8BPPDataTo8BPPBufferTransZNBClipPixelate", f_transznbclippixelate8, s8mz, fx8mz, false, OP_PIXNB8, px, py, zv, &g_clips[c]);
			runCase("Blt8BPPDataTo8BPPBufferTransZNBClipColor", f_transznbclipcolor8, s8mz, fx8mz, false, OP_COLOR8, px, py, zv, &g_clips[c]);
			runCase("Blt8BPPDataTo8BPPBufferShadowZClip", f_shadowzclip8, s8mz, fx8mz, false, OP_SHADOWZ8, px, py, zv, &g_clips[c]);
			runCase("Blt8BPPDataTo8BPPBufferShadowZNBClip", f_shadowznbclip8, s8mz, fx8mz, false, OP_SHADOWZNB8, px, py, zv, &g_clips[c]);
			runCase("Blt8BPPDataTo8BPPBufferTransShadowZClip", f_transshadowzclip8, s8mz, fx8mz, false, OP_TRANSSHADOW8, px, py, zv, &g_clips[c]);
			runCase("Blt8BPPDataTo8BPPBufferTransShadowZNBClip", f_transshadowznbclip8, s8mz, fx8mz, false, OP_TRANSSHADOWNB8, px, py, zv, &g_clips[c]);
		}

		// Shadow family (deliberate deviation, see the port comments): the asm's word
		// read-modify-write on the 8-bit destination is irreparably out of bounds at the
		// buffer edge, so both variants use the family's 8-bit pShade8 mapping (no z test)
		runCase("Blt8BPPDataTo8BPPBufferShadow", f_shadow8, s8m, fx8m, false, OP_SHADOW8, qx, qy, zv, &noClip);
		for (int c = 0; c < 4; c++)
			runCase("Blt8BPPDataTo8BPPBufferShadowClip", f_shadowclip8, s8mz, fx8mz, false, OP_SHADOW8, px, py, zv, &g_clips[c]);

		// 16-bit destination clip family (A-D1f tranche 3): pixelate address gate,
		// 254 shadow with z write, below-or-equal double z test
		for (int c = 0; c < 4; c++)
		{
			runCase("Blt8BPPDataTo16BPPBufferTransZClipPixelate", f_transzclippixelate16, s8mz, fx8mz, false, OP_PIXCLIP_Z, px, py, zv, &g_clips[c]);
			runCase("Blt8BPPDataTo16BPPBufferTransZNBClipPixelate", f_transznbclippixelate16, s8mz, fx8mz, false, OP_PIXCLIP_ZNB, px, py, zv, &g_clips[c]);
			runCase("Blt8BPPDataTo16BPPBufferTransShadowZClip", f_transshadowzclip16, s8mz, fx8mz, false, OP_TRANSSHADOW_Z, px, py, zv, &g_clips[c]);
			runCase("Blt8BPPDataTo16BPPBufferTransShadowBelowOrEqualZNBClip", f_belowshadowznbclip16, s8mz, fx8mz, false, OP_BELOW_ZNB, px, py, zv, &g_clips[c]);
		}

		// A-D1f tranche 4 (16bpp tranche 2): colour-fail clip, 16-bit mono template,
		// outline and intensity families on the 254-stamped sprites; Mask and the
		// mirrored ETRLE blit on in-window positions (both unclipped upstream)
		g_outline = (i & 1) != 0; g_outlineColor = (UINT16)(0xf000u | zv);
		for (int c = 0; c < 4; c++)
		{
			runCase("Blt8BPPDataTo16BPPBufferTransZNBClipColor", f_transznbclipcolor16, s8mz, fx8mz, false, OP_COLOR_ZNB, px, py, zv, &g_clips[c]);
			runCase("Blt8BPPDataTo16BPPBufferOutlineZClip", f_outlinezclip16, s8mz, fx8mz, false, OP_OUTLINE_Z, px, py, zv, &g_clips[c]);
			runCase("Blt8BPPDataTo16BPPBufferOutlineZPixelateObscuredClip", f_outlinepixobsclip16, s8mz, fx8mz, false, OP_OUTLINE_PIXCLIP, px, py, zv, &g_clips[c]);
			runCase("Blt8BPPDataTo16BPPBufferOutlineShadowClip", f_outlineshadowclip16, s8mz, fx8mz, false, OP_SHADOW16, px, py, zv, &g_clips[c]);
			runCase("Blt8BPPDataTo16BPPBufferIntensityZClip", f_intensityzclip16, s8mz, fx8mz, false, OP_INTENSITY_Z, px, py, zv, &g_clips[c]);
			runCase("Blt8BPPDataTo16BPPBufferIntensityZNBClip", f_intensityznbclip16, s8mz, fx8mz, false, OP_INTENSITY_ZNB, px, py, zv, &g_clips[c]);
			runCase("Blt8BPPDataTo16BPPBufferIntensityClip", f_intensityclip16, s8mz, fx8mz, false, OP_INTENSITY, px, py, zv, &g_clips[c]);
		}
		runCase("Blt8BPPDataTo16BPPBufferMonoShadow", f_monoshadow16, s8m, fx8m, false, OP_MONO16, qx, qy, zv, &noClip);
		runCase("Blt8BPPDataTo16BPPBufferOutlineZ", f_outlinez16, s8m, fx8m, false, OP_OUTLINE_Z, qx, qy, zv, &noClip);
		runCase("Blt8BPPDataTo16BPPBufferOutlineZNB", f_outlineznb16, s8m, fx8m, false, OP_OUTLINE_ZNB, qx, qy, zv, &noClip);
		runCase("Blt8BPPDataTo16BPPBufferOutlineZPixelateObscured", f_outlinepixobs16, s8m, fx8m, false, OP_OUTLINE_PIX, qx, qy, zv, &noClip);
		runCase("Blt8BPPDataTo16BPPBufferIntensityZ", f_intensityz16, s8m, fx8m, false, OP_INTENSITY_Z, qx, qy, zv, &noClip);
		runCase("Blt8BPPDataTo16BPPBufferIntensityZNB", f_intensityznb16, s8m, fx8m, false, OP_INTENSITY_ZNB, qx, qy, zv, &noClip);
		runCase("Blt8BPPDataTo16BPPBufferIntensity", f_intensity16, s8m, fx8m, false, OP_INTENSITY, qx, qy, zv, &noClip);
		runCase("Blt8BPPDataTo16BPPBufferMask", f_mask16, s8, fx8, false, OP_PAL16, qx, qy, zv, &noClip);
		runCase("Blt8BPPDataTo16BPPBufferTransMirror", f_transmirror16, s8, fx8, false, OP_MIRROR16, qx, qy, zv, &noClip);

		// BlitZRect: clipped rect fill of the 16-bit z buffer (uses the global screen ClippingRect).
		// The rect must properly intersect the window: upstream only guards width/height == 0,
		// a rect entirely beyond an edge wraps to a huge UINT32 extent and would overrun.
		{
			int L = -4 + (int)t_rand(WIN_W), T = -3 + (int)t_rand(WIN_H);
			int R = L + 1 + (int)t_rand(WIN_W), B = T + 1 + (int)t_rand(WIN_H);
			if (R <= 0) R = 1; if (B <= 0) B = 1;
			Bufs got, want;
			got.clear(zv); want.clear(zv);
			ClippingRect.iLeft = 0; ClippingRect.iTop = 0; ClippingRect.iRight = WIN_W; ClippingRect.iBottom = WIN_H;
			(void)BlitZRect(&got.z[0][0], WIN_W * 2, (INT16)L, (INT16)T, (INT16)R, (INT16)B, zv);
			int cl = L < 0 ? 0 : L, cr = R > WIN_W ? WIN_W : R, ct = T < 0 ? 0 : T, cb = B > WIN_H ? WIN_H : B;
			for (int y = ct; y < cb; y++) for (int x = cl; x < cr; x++) want.z[y][x] = zv;
			if (!(got == want))
			{
				int dx, dy; got.diffAt(want, dx, dy);
				printf("FAIL BlitZRect rect %d,%d-%d,%d zval %u: first diff at %d,%d\n", L, T, R, B, zv, dx, dy);
				fails++;
			}
		}

		// A-D1f tranche 3 raw rect copies: 16bpp transparent-skip copy and the plain 8-bit
		// row copy (both unclipped, so the rects stay in-window), plus the mirrored copy
		// that clips through the global ClippingRect (its clipregion is hardcoded NULL).
		// The mirrored copy honors the source origin as well as RightSkip.
		{
			enum { RW = 12, RH = 9 };
			UINT16 src16[RH + 2][RW + 4];
			UINT8  src8 [RH + 2][RW + 4];
			const UINT16 trans = 0x1234;
			for (int y = 0; y < RH + 2; y++) for (int x = 0; x < RW + 4; x++)
			{
				src16[y][x] = (UINT16)t_rand(0x10000);
				src8[y][x]  = (UINT8)t_rand(256);
				if (((x * 7 + y * 3) & 7) == 0) src16[y][x] = trans;
			}
			int sx = (int)t_rand(5), sy = (int)t_rand(2);
			int dxp = (int)t_rand(WIN_W - RW), dyp = (int)t_rand(WIN_H - RH);
			{
				Bufs got, want;
				got.clear(zv); want.clear(zv);
				Blt16BPPTo16BPPTrans(got.dst[0], PITCH, src16[0], (RW + 4) * 2, dxp, dyp, sx, sy, RW, RH, trans);
				for (int y = 0; y < RH; y++) for (int x = 0; x < RW; x++)
					if (src16[sy + y][sx + x] != trans) want.dst[dyp + y][dxp + x] = src16[sy + y][sx + x];
				if (!(got == want))
				{
					int dx, dy; got.diffAt(want, dx, dy);
					printf("FAIL Blt16BPPTo16BPPTrans at src %d,%d dst %d,%d: first diff at %d,%d\n", sx, sy, dxp, dyp, dx, dy);
					fails++;
				}
			}
			{
				Bufs got, want;
				got.clear(zv); want.clear(zv);
				Blt8BPPTo8BPP(got.dst8[0], WIN_W, src8[0], RW + 4, dxp, dyp, sx, sy, RW, RH);
				for (int y = 0; y < RH; y++) memcpy(want.dst8[dyp + y] + dxp, src8[sy + y] + sx, RW);
				if (!(got == want))
				{
					int dx, dy; got.diffAt(want, dx, dy);
					printf("FAIL Blt8BPPTo8BPP at src %d,%d dst %d,%d: first diff at %d,%d\n", sx, sy, dxp, dyp, dx, dy);
					fails++;
				}
			}
			for (int c = 0; c < 4; c++)
			{
				int cl = g_clips[c].iLeft, cR = g_clips[c].iRight, cT = g_clips[c].iTop, cB = g_clips[c].iBottom;
				int LS = cl - (cl < px ? cl : px); if (LS > RW) LS = RW;
				int RS = ((cR > px + RW ? cR : px + RW) - cR); if (RS > RW) RS = RW;
				int TS = cT - (cT < py ? cT : py); if (TS > RH) TS = RH;
				int BS = ((cB > py + RH ? cB : py + RH) - cB); if (BS > RH) BS = RH;
				int len = (int)RW - LS - RS, cx = cl > px ? cl : px;
				ClippingRect.iLeft = cl; ClippingRect.iTop = cT; ClippingRect.iRight = cR; ClippingRect.iBottom = cB;
				Bufs got, want;
				got.clear(zv); want.clear(zv);
				Blt16BPPTo16BPPMirror(got.dst[0], PITCH, src16[0], (RW + 4) * 2, px, py, sx, sy, RW, RH);
				for (int y = TS; y < (int)RH - BS; y++)
					for (int k = 0; k < len; k++)
						want.dst[py + y][cx + len - 1 - k] = src16[sy + y][sx + RS + k];
				if (!(got == want))
				{
					int dx, dy; got.diffAt(want, dx, dy);
					printf("FAIL Blt16BPPTo16BPPMirror clip %d at dst %d,%d: first diff at %d,%d\n", c, px, py, dx, dy);
					fails++;
				}
			}
			ClippingRect.iLeft = 0; ClippingRect.iTop = 0; ClippingRect.iRight = WIN_W; ClippingRect.iBottom = WIN_H;
		}
	}
	if (fails == 0) { printf("PASS blit_test\n"); return 0; }
	printf("%d failure(s)\n", fails);
	return 1;
}
