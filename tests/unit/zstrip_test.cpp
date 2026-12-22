// zstrip_test.cpp - A-D1f-5 differential gate for the renderworld.cpp z-strip blitter ports
// (D-016/D-017), now living in their own TU (src/TileEngine/renderworld_zblitters.cpp) so the
// test can link them without the whole renderworld closure. Same pattern as blit_test/runCase:
// synthetic 8-bit ETRLE sprites are blitted through the REAL exported functions and compared
// pixel-exactly against reference implementations computed straight from the source matrix.
// Covered: Blt8BPPDataTo16BPPBufferTransZTransShadowIncClip (z <= column level draws, level
// written back, 254 darkens via ShadeTable), ...IncObscureClip (obscured pixels pass only
// through the address-bit-1/row-parity checkerboard), Zero8BPPDataTo16BPPBufferTransparent
// (erases the silhouette), Blt8BPPDataTo16BPPBufferTransInvZ (draws only where z == usZValue,
// z untouched) and IsTileRedundent (redundant while every opaque pixel's z >= usZValue,
// signed compare). A-D1f-6 added the TransZInc* clip trio — TransZIncClip (strict z < level),
// ...ZSameZBurnsThrough (z <= level: an equal z burns through) and ...ObscureClip (z >= level
// pixels pass only through the same checkerboard, no 254 shadow path) — which step their
// z-strip columns by Z_STRIP_DELTA_Y instead of Z_SUBLAYERS. The per-column z levels are
// recomputed from the ZStripInfo description (first strip width, then 20-column strips,
// +/-delta per signed change byte) — a path independent of ja2_zstrip_cols. Unlike blit_test,
// dst and ShadeTable carry nonzero patterns so a missed/extra shadow or palette write cannot
// cancel against the clear value.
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

// link-time definitions for engine externs the blit TUs reference
void _FailMessage(const char *, unsigned int, const char *, const char *) {}
UINT16 Get16BPPColor(UINT32 v) { return (UINT16)v; }
UINT16 ShadeTable[65536];       // filled with a nonzero pattern in main()
UINT16 IntensityTable[65536];   // linked-in vobject_blitters TU references it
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

// Z_SUBLAYERS straight from renderworld.h (pulled late, after the stubs above, like vsurface.h)
#include "renderworld.h"
// the five exported functions under test (declarations mirror renderworld.h / worldman.h;
// the linker checks them against the real definitions in renderworld_zblitters.cpp)
BOOLEAN Blt8BPPDataTo16BPPBufferTransZTransShadowIncClip( UINT16 *pBuffer, UINT32 uiDestPitchBYTES, UINT16 *pZBuffer, UINT16 usZValue, HVOBJECT hSrcVObject, INT32 iX, INT32 iY, UINT16 usIndex, SGPRect *clipregion, INT16 sZIndex, UINT16 *p16BPPPalette );
BOOLEAN Blt8BPPDataTo16BPPBufferTransZTransShadowIncObscureClip( UINT16 *pBuffer, UINT32 uiDestPitchBYTES, UINT16 *pZBuffer, UINT16 usZValue, HVOBJECT hSrcVObject, INT32 iX, INT32 iY, UINT16 usIndex, SGPRect *clipregion, INT16 sZIndex, UINT16 *p16BPPPalette );
BOOLEAN Zero8BPPDataTo16BPPBufferTransparent( UINT16 *pBuffer, UINT32 uiDestPitchBYTES, HVOBJECT hSrcVObject, INT32 iX, INT32 iY, UINT16 usIndex );
BOOLEAN Blt8BPPDataTo16BPPBufferTransInvZ( UINT16 *pBuffer, UINT32 uiDestPitchBYTES, UINT16 *pZBuffer, UINT16 usZValue, HVOBJECT hSrcVObject, INT32 iX, INT32 iY, UINT16 usIndex );
BOOLEAN IsTileRedundent( UINT32 uiDestPitchBYTES, UINT16 *pZBuffer, UINT16 usZValue, HVOBJECT hSrcVObject, INT32 iX, INT32 iY, UINT16 usIndex );
// A-D1f-6: the TransZInc* clip trio (declarations mirror renderworld.h; the linker checks
// them against the real definitions in renderworld_zblitters.cpp)
BOOLEAN Blt8BPPDataTo16BPPBufferTransZIncClip( UINT16 *pBuffer, UINT32 uiDestPitchBYTES, UINT16 *pZBuffer, UINT16 usZValue, HVOBJECT hSrcVObject, INT32 iX, INT32 iY, UINT16 usIndex, SGPRect *clipregion);
BOOLEAN Blt8BPPDataTo16BPPBufferTransZIncClipZSameZBurnsThrough( UINT16 *pBuffer, UINT32 uiDestPitchBYTES, UINT16 *pZBuffer, UINT16 usZValue, HVOBJECT hSrcVObject, INT32 iX, INT32 iY, UINT16 usIndex, SGPRect *clipregion, INT16 sZStripIndex );
BOOLEAN Blt8BPPDataTo16BPPBufferTransZIncObscureClip( UINT16 *pBuffer, UINT32 uiDestPitchBYTES, UINT16 *pZBuffer, UINT16 usZValue, HVOBJECT hSrcVObject, INT32 iX, INT32 iY, UINT16 usIndex, SGPRect *clipregion);

// deterministic PRNG (independent of the engine's)
static unsigned long long t_rng = 0x9e3779b97f4a7c15ULL;
static unsigned t_rand(unsigned n) { t_rng = t_rng * 6364136223846793005ULL + 1442695040888963407ULL; return (unsigned)((t_rng >> 33) % n); }

struct Sprite
{
	unsigned w, h;
	std::vector<unsigned> px;              // 0 = transparent, else 8-bit palette index
	std::vector<unsigned char> etrle;
};

// zeroFromX: transparent pixels at x >= zeroFromX are encoded as literal runs of 0x00 data
// bytes (non-canonical on purpose — pins the run-aware EOL skip right of the clip window)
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
	for (unsigned k = 0; k < w * h / 40; k++) s.px[t_rand(w * h)] = 254;   // guarantee shadow-marker pixels
	if (zeroFromX >= 0 && (unsigned)zeroFromX < (int)w)
		for (unsigned k = 0; k < w * h / 60; k++) { unsigned i = t_rand(w * h); if (i % w >= (unsigned)zeroFromX) s.px[i] = 0; }
	for (unsigned y = 0; y < h; y++) encodeLine8(s, y, s.etrle, zeroFromX);
	return s;
}

// ---- fixture: one SGPVObject with a single sub-object (usIndex 0) + ZStripInfo[0] ----
static UINT16 g_pal16[256];
static INT8 g_zchange[16];
struct ZFixture
{
	SGPVObject vo;
	ETRLEObject etrle;
	ZStripInfo zinfo;
	ZStripInfo *zstrips[1];
	UINT16 shades[HVOBJECT_SHADE_TABLES][256];

	ZFixture(const Sprite &s)
	{
		memset(&vo, 0, sizeof(vo));
		vo.pPixData = (PTR)s.etrle.data();
		vo.uiSizePixData = (UINT32)s.etrle.size();
		vo.ubBitDepth = 8;
		vo.pETRLEObject = &etrle;
		memset(&etrle, 0, sizeof(etrle));
		etrle.uiDataOffset = 0;
		etrle.uiDataLength = (UINT32)s.etrle.size();
		etrle.usWidth = (UINT16)s.w;
		etrle.usHeight = (UINT16)s.h;
		for (int i = 0; i < 256; i++)
		{
			unsigned r = t_rand(32), g = t_rand(64), b = t_rand(32);
			g_pal16[i] = (UINT16)((r << 11) | (g << 5) | b);
			if (g_pal16[i] == 0) g_pal16[i] = 0x0808;   // keep palette entries nonzero-ish
		}
		vo.pShadeCurrent = g_pal16;
		// z-strip description: initial level change, a short first strip, then 20-column strips
		// with -1/0/+1 changes (the only values the pre-skip switch in the prologue handles)
		zinfo.bInitialZChange = (INT8)((int)t_rand(5) - 2);
		zinfo.ubFirstZStripWidth = (UINT8)(1 + t_rand(20));
		zinfo.ubNumberOfZChanges = sizeof(g_zchange);
		for (unsigned i = 0; i < sizeof(g_zchange); i++) g_zchange[i] = (INT8)((int)t_rand(3) - 1);
		zinfo.pbZChange = g_zchange;
		zstrips[0] = &zinfo;
		vo.ppZStripInfo = zstrips;
	}
};

// clip-window math replicated from the shared C prologues (original engine code; the ETRLE
// fixture keeps sOffsetX/sOffsetY == 0 so iTempX/iTempY are the passed iX/iY)
static void windowOf(const Sprite &s, int iX, int iY, const SGPRect *clip,
                     int &LeftSkip, int &RightSkip, int &TopSkip, int &BottomSkip)
{
	int ClipX1 = clip->iLeft, ClipY1 = clip->iTop, ClipX2 = clip->iRight, ClipY2 = clip->iBottom;
	int w = (int)s.w, h = (int)s.h;
	LeftSkip = (ClipX1 - (ClipX1 < iX ? ClipX1 : iX)); if (LeftSkip > w) LeftSkip = w;
	RightSkip = ((ClipX2 > iX + w ? ClipX2 : iX + w) - ClipX2); if (RightSkip > w) RightSkip = w;
	TopSkip = (ClipY1 - (ClipY1 < iY ? ClipY1 : iY)); if (TopSkip > h) TopSkip = h;
	BottomSkip = ((ClipY2 > iY + h ? ClipY2 : iY + h) - ClipY2); if (BottomSkip > h) BottomSkip = h;
}

// per-column z levels of the blitted span, recomputed from the ZStripInfo description —
// reproduces the prologue arithmetic of the Inc blitters (upstream C code) and then the
// 20-column strip walk (ja2_zstrip_cols semantics) along a path of its own. colDelta is the
// per-change step and the one real split between the two families: the TransZTransShadow pair
// steps by Z_SUBLAYERS, the TransZInc* trio by Z_STRIP_DELTA_Y (Z_SUBLAYERS*10) — both scale
// the initial change byte by Z_STRIP_DELTA_Y in the prologue. Both families now enter the
// pre-skip change loop when LeftSkip >= ubFirstZStripWidth after fixing the Shadow pair's
// upstream comparison against usZColsToGo.
static void refZCols(UINT16 zval, const ZStripInfo &zi, int LeftSkip, int n, UINT16 colDelta, bool preSkipFromFirstWidth, UINT16 *out)
{
	UINT16 startLevel = (UINT16)((INT16)zval + (INT16)zi.bInitialZChange * Z_SUBLAYERS * 10);
	UINT16 startCols;
	if (LeftSkip > zi.ubFirstZStripWidth)
	{
		startCols = (UINT16)(LeftSkip - zi.ubFirstZStripWidth);
		startCols = (UINT16)(20 - (startCols % 20));
	}
	else if (LeftSkip < zi.ubFirstZStripWidth)
		startCols = (UINT16)(zi.ubFirstZStripWidth - LeftSkip);
	else
		startCols = 20;
	UINT16 startIdx = 0;
	if (preSkipFromFirstWidth ? (LeftSkip >= (int)zi.ubFirstZStripWidth) : (LeftSkip >= (int)startCols))
	{
		startIdx = (UINT16)(1 + ((LeftSkip - zi.ubFirstZStripWidth) / 20));
		for (UINT16 k = 0; k < startIdx; k++)
		{
			switch (zi.pbZChange[k])
			{
			case -1: startLevel -= colDelta; break;
			case 0:  break;
			case 1:  startLevel += colDelta; break;
			}
		}
	}
	UINT16 z = startLevel, togo = startCols, idx = startIdx;
	for (int c = 0; c < n; c++)
	{
		out[c] = z;
		if (c + 1 < n && --togo == 0)
		{
			INT8 d = zi.pbZChange[idx++];
			if (d > 0) z += colDelta; else if (d < 0) z -= colDelta;
			togo = 20;
		}
	}
}

struct Bufs
{
	alignas(4) UINT16 dst[WIN_H][WIN_W];   // word alignment pins the edi&2 parity the checkerboard gate relies on
	UINT16 z[WIN_H][WIN_W];
	void clear()
	{
		// dst/z carry nonzero patterns straddling the z-strip levels: z-test branch coverage is
		// real, and a missed or spurious pixel write can never cancel against the clear value
		for (unsigned y = 0; y < WIN_H; y++) for (unsigned x = 0; x < WIN_W; x++)
		{ dst[y][x] = (UINT16)(0x2108 + ((y * 5 + x * 3) & 0xff)); z[y][x] = (UINT16)((y * 7 + x * 11) & 0xff); }
	}
	bool operator==(const Bufs &o) const { return !memcmp(dst, o.dst, sizeof(dst)) && !memcmp(z, o.z, sizeof(z)); }
	void diffAt(const Bufs &o, int &dx, int &dy) const
	{
		for (int y = 0; y < WIN_H; y++) for (int x = 0; x < WIN_W; x++)
			if (dst[y][x] != o.dst[y][x] || z[y][x] != o.z[y][x]) { dx = x; dy = y; return; }
		dx = dy = -1;
	}
};

// ---- reference implementations (semantics of the asm blocks, applied to the source matrix) ----

// TransZTransShadowIncClip: draws where z <= the column level (unsigned), writes the level
// back, 254 darkens through ShadeTable instead of the palette
static void refIncClip(Bufs &b, const Sprite &s, const ZFixture &fx, int iX, int iY, UINT16 zval, const SGPRect *clip)
{
	int LS, RS, TS, BS;
	windowOf(s, iX, iY, clip, LS, RS, TS, BS);
	int n = (int)s.w - LS - RS;
	if (n <= 0 || (int)s.h - TS - BS <= 0) return;
	static std::vector<UINT16> zcol; if (zcol.size() < (size_t)n) zcol.resize(n);
	refZCols(zval, fx.zinfo, LS, n, Z_SUBLAYERS, true, zcol.data());
	for (int y = TS; y < (int)s.h - BS; y++)
	{
		int dy = iY + y;
		if (dy < 0 || dy >= WIN_H) continue;
		for (int x = LS; x < (int)s.w - RS; x++)
		{
			int dx = iX + x;
			if (dx < 0 || dx >= WIN_W) continue;
			unsigned px = s.px[y * s.w + x];
			if (px == 0) continue;
			UINT16 *d = &b.dst[dy][dx], *zp = &b.z[dy][dx], zc = zcol[x - LS];
			if (*zp > zc) continue;
			*zp = zc;
			*d = (px == 254) ? ShadeTable[*d] : g_pal16[px];
		}
	}
}

// TransZTransShadowIncObscureClip: z < level draws normally; obscured (z >= level) pixels pass
// only through the checkerboard — address bit 1 against the absolute destination row parity —
// and both paths write the level back
static void refIncObscureClip(Bufs &b, const Sprite &s, const ZFixture &fx, int iX, int iY, UINT16 zval, const SGPRect *clip)
{
	int LS, RS, TS, BS;
	windowOf(s, iX, iY, clip, LS, RS, TS, BS);
	int n = (int)s.w - LS - RS;
	if (n <= 0 || (int)s.h - TS - BS <= 0) return;
	static std::vector<UINT16> zcol; if (zcol.size() < (size_t)n) zcol.resize(n);
	refZCols(zval, fx.zinfo, LS, n, Z_SUBLAYERS, true, zcol.data());
	for (int y = TS; y < (int)s.h - BS; y++)
	{
		int dy = iY + y;
		if (dy < 0 || dy >= WIN_H) continue;
		for (int x = LS; x < (int)s.w - RS; x++)
		{
			int dx = iX + x;
			if (dx < 0 || dx >= WIN_W) continue;
			unsigned px = s.px[y * s.w + x];
			if (px == 0) continue;
			UINT16 *d = &b.dst[dy][dx], *zp = &b.z[dy][dx], zc = zcol[x - LS];
			if (*zp >= zc)
			{
				bool bit1 = (((uintptr_t)d) >> 1) & 1;
				if ((dy & 1) ? !bit1 : bit1) continue;   // obscured and off-checkerboard: dropped
			}
			*zp = zc;
			*d = (px == 254) ? ShadeTable[*d] : g_pal16[px];
		}
	}
}

// ---- A-D1f-6: the TransZInc* clip trio — same walk, columns stepped by Z_STRIP_DELTA_Y, no
// 254 shadow path (254 is an ordinary palette index here) ----

// TransZIncClip: draws strictly where z < the column level (a pixel already at the level is
// kept), plain palette write, level written back
static void refZIncClip(Bufs &b, const Sprite &s, const ZFixture &fx, int iX, int iY, UINT16 zval, const SGPRect *clip)
{
	int LS, RS, TS, BS;
	windowOf(s, iX, iY, clip, LS, RS, TS, BS);
	int n = (int)s.w - LS - RS;
	if (n <= 0 || (int)s.h - TS - BS <= 0) return;
	static std::vector<UINT16> zcol; if (zcol.size() < (size_t)n) zcol.resize(n);
	refZCols(zval, fx.zinfo, LS, n, Z_STRIP_DELTA_Y, true, zcol.data());
	for (int y = TS; y < (int)s.h - BS; y++)
	{
		int dy = iY + y;
		if (dy < 0 || dy >= WIN_H) continue;
		for (int x = LS; x < (int)s.w - RS; x++)
		{
			int dx = iX + x;
			if (dx < 0 || dx >= WIN_W) continue;
			unsigned px = s.px[y * s.w + x];
			if (px == 0) continue;
			UINT16 *d = &b.dst[dy][dx], *zp = &b.z[dy][dx], zc = zcol[x - LS];
			if (*zp < zc) { *zp = zc; *d = g_pal16[px]; }
		}
	}
}

// TransZIncClipZSameZBurnsThrough: identical but the z test is <= — a pixel sitting exactly at
// the column level burns through and is redrawn
static void refZSameBurnsThrough(Bufs &b, const Sprite &s, const ZFixture &fx, int iX, int iY, UINT16 zval, const SGPRect *clip)
{
	int LS, RS, TS, BS;
	windowOf(s, iX, iY, clip, LS, RS, TS, BS);
	int n = (int)s.w - LS - RS;
	if (n <= 0 || (int)s.h - TS - BS <= 0) return;
	static std::vector<UINT16> zcol; if (zcol.size() < (size_t)n) zcol.resize(n);
	refZCols(zval, fx.zinfo, LS, n, Z_STRIP_DELTA_Y, true, zcol.data());
	for (int y = TS; y < (int)s.h - BS; y++)
	{
		int dy = iY + y;
		if (dy < 0 || dy >= WIN_H) continue;
		for (int x = LS; x < (int)s.w - RS; x++)
		{
			int dx = iX + x;
			if (dx < 0 || dx >= WIN_W) continue;
			unsigned px = s.px[y * s.w + x];
			if (px == 0) continue;
			UINT16 *d = &b.dst[dy][dx], *zp = &b.z[dy][dx], zc = zcol[x - LS];
			if (*zp <= zc) { *zp = zc; *d = g_pal16[px]; }
		}
	}
}

// TransZIncObscureClip: z < level draws normally; obscured (z >= level) pixels pass only
// through the checkerboard — the port's (uiLineFlag+TopSkip+r)&1 row parity equals the
// destination row's parity (iTempY&1 + y ≡ dy), so the gate is address bit 1 against dy parity;
// no 254 shadow path, level written back on both routes
static void refZIncObscureClip(Bufs &b, const Sprite &s, const ZFixture &fx, int iX, int iY, UINT16 zval, const SGPRect *clip)
{
	int LS, RS, TS, BS;
	windowOf(s, iX, iY, clip, LS, RS, TS, BS);
	int n = (int)s.w - LS - RS;
	if (n <= 0 || (int)s.h - TS - BS <= 0) return;
	static std::vector<UINT16> zcol; if (zcol.size() < (size_t)n) zcol.resize(n);
	refZCols(zval, fx.zinfo, LS, n, Z_STRIP_DELTA_Y, true, zcol.data());
	for (int y = TS; y < (int)s.h - BS; y++)
	{
		int dy = iY + y;
		if (dy < 0 || dy >= WIN_H) continue;
		for (int x = LS; x < (int)s.w - RS; x++)
		{
			int dx = iX + x;
			if (dx < 0 || dx >= WIN_W) continue;
			unsigned px = s.px[y * s.w + x];
			if (px == 0) continue;
			UINT16 *d = &b.dst[dy][dx], *zp = &b.z[dy][dx], zc = zcol[x - LS];
			if (*zp >= zc)
			{
				bool bit1 = (((uintptr_t)d) >> 1) & 1;
				if ((dy & 1) ? !bit1 : bit1) continue;   // obscured and off-checkerboard: dropped
			}
			*zp = zc;
			*d = g_pal16[px];
		}
	}
}

// Zero...Transparent: writes 0 over the whole sprite silhouette (unclipped, in-bounds only)
static void refZero(Bufs &b, const Sprite &s, int iX, int iY)
{
	for (unsigned y = 0; y < s.h; y++) for (unsigned x = 0; x < s.w; x++)
		if (s.px[y * s.w + x] != 0) b.dst[iY + y][iX + x] = 0;
}

// TransInvZ: draws only where z == usZValue (palette from pShadeCurrent), z untouched
static void refInvZ(Bufs &b, const Sprite &s, int iX, int iY, UINT16 zval)
{
	for (unsigned y = 0; y < s.h; y++) for (unsigned x = 0; x < s.w; x++)
	{
		unsigned px = s.px[y * s.w + x];
		if (px != 0 && b.z[iY + y][iX + x] == zval) b.dst[iY + y][iX + x] = g_pal16[px];
	}
}

// IsTileRedundent: redundant while every opaque pixel satisfies (signed) usZValue <= z
static bool refRedundent(const Bufs &b, const Sprite &s, int iX, int iY, UINT16 zval)
{
	bool hidden = true;
	for (unsigned y = 0; y < s.h && hidden == true; y++) for (unsigned x = 0; x < s.w; x++)
	{
		if (s.px[y * s.w + x] == 0) continue;
		if ((INT16)zval > (INT16)b.z[iY + y][iX + x]) { hidden = false; break; }
	}
	return hidden;
}

// ---- runners (blit_test/runCase pattern) ----
static void runBlit(const char *name, void (*fn)(Bufs &, ZFixture &, int, int, UINT16, const SGPRect *),
                    Sprite &s, ZFixture &fx, int iX, int iY, UINT16 zval, const SGPRect *clip,
                    void (*ref)(Bufs &, const Sprite &, const ZFixture &, int, int, UINT16, const SGPRect *))
{
	Bufs got, want;
	got.clear(); want.clear();
	fn(got, fx, iX, iY, zval, clip);
	ref(want, s, fx, iX, iY, zval, clip);
	if (!(got == want))
	{
		int dx, dy; got.diffAt(want, dx, dy);
		printf("FAIL %s at (%d,%d) sprite %ux%u zval %u: first diff at %d,%d (got dst=%04x z=%04x want dst=%04x z=%04x)\n",
		       name, iX, iY, s.w, s.h, zval, dx, dy,
		       dx >= 0 ? got.dst[dy][dx] : 0, dx >= 0 ? got.z[dy][dx] : 0,
		       dx >= 0 ? want.dst[dy][dx] : 0, dx >= 0 ? want.z[dy][dx] : 0);
		fails++;
	}
}

static void runUnclipped(const char *name, void (*fn)(Bufs &, ZFixture &, int, int, UINT16, const SGPRect *),
                         Sprite &s, ZFixture &fx, int iX, int iY, UINT16 zval,
                         void (*ref)(Bufs &, const Sprite &, const ZFixture &, int, int, UINT16, const SGPRect *))
{
	Bufs got, want;
	got.clear(); want.clear();
	fn(got, fx, iX, iY, zval, NULL);
	ref(want, s, fx, iX, iY, zval, NULL);
	if (!(got == want))
	{
		int dx, dy; got.diffAt(want, dx, dy);
		printf("FAIL %s at (%d,%d) sprite %ux%u zval %u: first diff at %d,%d (got dst=%04x z=%04x want dst=%04x z=%04x)\n",
		       name, iX, iY, s.w, s.h, zval, dx, dy,
		       dx >= 0 ? got.dst[dy][dx] : 0, dx >= 0 ? got.z[dy][dx] : 0,
		       dx >= 0 ? want.dst[dy][dx] : 0, dx >= 0 ? want.z[dy][dx] : 0);
		fails++;
	}
}

static void runRedundent(const char *name, BOOLEAN (*fn)(UINT32, UINT16 *, UINT16, HVOBJECT, INT32, INT32, UINT16),
                         Sprite &s, ZFixture &fx, int iX, int iY, UINT16 zval)
{
	Bufs got, pristine;
	got.clear(); pristine = got;
	BOOLEAN r = fn(PITCH, &got.z[0][0], zval, &fx.vo, iX, iY, 0);
	bool want = refRedundent(got, s, iX, iY, zval);
	if (r != (BOOLEAN)want || !(got == pristine))
	{
		int dx, dy; got.diffAt(pristine, dx, dy);
		printf("FAIL %s at (%d,%d) sprite %ux%u zval %u: got %d want %d, buffers %s (first diff at %d,%d)\n",
		       name, iX, iY, s.w, s.h, zval, (int)r, (int)want, (got == pristine) ? "clean" : "DIRTY", dx, dy);
		fails++;
	}
}

// ---- wrappers per exported function ----
static void f_incclip(Bufs &b, ZFixture &fx, int x, int y, UINT16 zval, const SGPRect *c)
	{ Blt8BPPDataTo16BPPBufferTransZTransShadowIncClip(&b.dst[0][0], PITCH, &b.z[0][0], zval, &fx.vo, x, y, 0, (SGPRect *)c, 0, g_pal16); }
static void f_incobscureclip(Bufs &b, ZFixture &fx, int x, int y, UINT16 zval, const SGPRect *c)
	{ Blt8BPPDataTo16BPPBufferTransZTransShadowIncObscureClip(&b.dst[0][0], PITCH, &b.z[0][0], zval, &fx.vo, x, y, 0, (SGPRect *)c, 0, g_pal16); }
static void f_zero(Bufs &b, ZFixture &fx, int x, int y, UINT16, const SGPRect *)
	{ Zero8BPPDataTo16BPPBufferTransparent(&b.dst[0][0], PITCH, &fx.vo, x, y, 0); }
static void f_invz(Bufs &b, ZFixture &fx, int x, int y, UINT16 zval, const SGPRect *)
	{ Blt8BPPDataTo16BPPBufferTransInvZ(&b.dst[0][0], PITCH, &b.z[0][0], zval, &fx.vo, x, y, 0); }
// A-D1f-6: the TransZInc* trio — palette comes from pShadeCurrent inside, ZSameZBurnsThrough
// picks its z-strip via sZStripIndex (0 here, like the single-sub-object fixture)
static void f_zincclip(Bufs &b, ZFixture &fx, int x, int y, UINT16 zval, const SGPRect *c)
	{ Blt8BPPDataTo16BPPBufferTransZIncClip(&b.dst[0][0], PITCH, &b.z[0][0], zval, &fx.vo, x, y, 0, (SGPRect *)c); }
static void f_zsame(Bufs &b, ZFixture &fx, int x, int y, UINT16 zval, const SGPRect *c)
	{ Blt8BPPDataTo16BPPBufferTransZIncClipZSameZBurnsThrough(&b.dst[0][0], PITCH, &b.z[0][0], zval, &fx.vo, x, y, 0, (SGPRect *)c, 0); }
static void f_zincobscure(Bufs &b, ZFixture &fx, int x, int y, UINT16 zval, const SGPRect *c)
	{ Blt8BPPDataTo16BPPBufferTransZIncObscureClip(&b.dst[0][0], PITCH, &b.z[0][0], zval, &fx.vo, x, y, 0, (SGPRect *)c); }

static void refZeroW(Bufs &b, const Sprite &s, const ZFixture &, int x, int y, UINT16, const SGPRect *) { refZero(b, s, x, y); }
static void refInvZW(Bufs &b, const Sprite &s, const ZFixture &, int x, int y, UINT16 zval, const SGPRect *) { refInvZ(b, s, x, y, zval); }

int main()
{
	// ShadeTable with a nonzero pattern so a shadow write is distinguishable from any palette
	// value or the clear pattern
	for (unsigned i = 0; i < 65536; i++) ShadeTable[i] = (UINT16)(0x4200 ^ (i * 26541u) ^ (i >> 3));

	// sprites: canonical ones for the general matrix; one with zero-literal runs strictly
	// right of every clip window used with it (pins the run-aware EOL skip in this TU too)
	Sprite sA = makeSprite8(40, 28, 1 << 30);
	Sprite sB = makeSprite8(33, 19, 1 << 30);
	Sprite sZL = makeSprite8(55, 26, 47);          // zero-literals at source x >= 47
	Sprite sD = makeSprite8(20, 14, 1 << 30);      // fully-in-bounds sprites for the unclipped trio
	Sprite sE = makeSprite8(37, 23, 1 << 30);
	ZFixture fA(sA), fB(sB), fZL(sZL), fD(sD), fE(sE);

	const SGPRect full = { 0, 0, WIN_W, WIN_H };
	const SGPRect clip1 = { 4, 2, 44, 30 };
	const SGPRect clip2 = { 2, 2, 40, 28 };
	const SGPRect clipZL = { 3, 1, 40, 25 };       // right edge 40 <= -7+47: clear of the zero-literals
	struct { int x, y; const SGPRect *c; } pos[] = {
		{ 2, 3, &full }, { -7, 5, &clip1 }, { 10, -6, &clip2 }, { 0, 0, &full }, { 5, 5, &clip2 },
	};

	// ---- the five z-strip clip blitters over the position/clip/zval matrix ----
	struct { const char *name;
	         void (*fn)(Bufs &, ZFixture &, int, int, UINT16, const SGPRect *);
	         void (*ref)(Bufs &, const Sprite &, const ZFixture &, int, int, UINT16, const SGPRect *); } clipblits[] = {
		{ "TransZTransShadowIncClip",        f_incclip,        refIncClip },
		{ "TransZTransShadowIncObscureClip", f_incobscureclip, refIncObscureClip },
		{ "TransZIncClip",                   f_zincclip,       refZIncClip },
		{ "TransZIncClipZSameZBurnsThrough", f_zsame,          refZSameBurnsThrough },
		{ "TransZIncObscureClip",            f_zincobscure,    refZIncObscureClip },
	};
	const UINT16 zvals[] = { 40, 90, 160 };
	for (unsigned cb = 0; cb < sizeof(clipblits) / sizeof(clipblits[0]); cb++)
	{
		for (unsigned pi = 0; pi < sizeof(pos) / sizeof(pos[0]); pi++)
			for (unsigned zi = 0; zi < sizeof(zvals) / sizeof(zvals[0]); zi++)
			{
				runBlit(clipblits[cb].name, clipblits[cb].fn, sA, fA, pos[pi].x, pos[pi].y, zvals[zi], pos[pi].c, clipblits[cb].ref);
				runBlit(clipblits[cb].name, clipblits[cb].fn, sB, fB, pos[pi].x, pos[pi].y, zvals[zi], pos[pi].c, clipblits[cb].ref);
			}
		// zero-literal sprite: non-canonical literal 0x00 runs strictly right of the window
		runBlit(clipblits[cb].name, clipblits[cb].fn, sZL, fZL, -7, 2, 90, &clipZL, clipblits[cb].ref);
		runBlit(clipblits[cb].name, clipblits[cb].fn, sZL, fZL, 0, 0, 160, &clipZL, clipblits[cb].ref);
	}

	// ---- A-D1f-6 boundary case: a flat z-strip (one strip over the whole sprite, zero
	// changes) makes every column level == zval, so the clear pattern hits z == level exactly.
	// zval 83 is the pattern value at global (5,4) — the sprite's top-left cell, which
	// makeSprite8 forces opaque: TransZIncClip must skip it, ZSameZBurnsThrough must burn
	// through and redraw it, ObscureClip must gate it through the checkerboard ----
	{
		Sprite sF = makeSprite8(30, 20, 1 << 30);
		ZFixture fF(sF);
		fF.zinfo.bInitialZChange = 0;
		fF.zinfo.ubFirstZStripWidth = (UINT8)sF.w;   // one strip covering the whole sprite
		for (unsigned i = 0; i < sizeof(g_zchange); i++) g_zchange[i] = 0;
		runBlit("TransZIncClip(flat)", f_zincclip, sF, fF, 5, 4, 83, &full, refZIncClip);
		runBlit("TransZIncClipZSameZBurnsThrough(flat)", f_zsame, sF, fF, 5, 4, 83, &full, refZSameBurnsThrough);
		runBlit("TransZIncObscureClip(flat)", f_zincobscure, sF, fF, 5, 4, 83, &full, refZIncObscureClip);
	}

	// ---- the unclipped trio (in-bounds only: no clipping in these code paths) ----
	struct { int x, y; }upos[] = { { 0, 0 }, { 3, 2 }, { 11, 9 }, { 8, 6 } };
	// the unclipped blitters walk the full sprite with no window math — hard-guarantee the
	// fixture fits, or a future position/sprite edit would silently write past the buffers
	if ((int)sD.w + 11 > WIN_W || (int)sD.h + 9 > WIN_H || (int)sE.w + 11 > WIN_W || (int)sE.h + 9 > WIN_H)
	{ printf("FAIL fixture: unclipped sprite exceeds the %dx%d window\n", WIN_W, WIN_H); return 1; }
	for (unsigned pi = 0; pi < sizeof(upos) / sizeof(upos[0]); pi++)
	{
		runUnclipped("Zero8BPPDataTo16BPPBufferTransparent", f_zero, sD, fD, upos[pi].x, upos[pi].y, 0, refZeroW);
		runUnclipped("Zero8BPPDataTo16BPPBufferTransparent", f_zero, sE, fE, upos[pi].x, upos[pi].y, 0, refZeroW);
		// z pattern (y*7+x*11)&0xff hits 77 exactly; 0x8000 is signed-negative (never > z)
		runUnclipped("Blt8BPPDataTo16BPPBufferTransInvZ", f_invz, sD, fD, upos[pi].x, upos[pi].y, 77, refInvZW);
		runUnclipped("Blt8BPPDataTo16BPPBufferTransInvZ", f_invz, sE, fE, upos[pi].x, upos[pi].y, 200, refInvZW);
		// redundancy: low zval mostly visible, high zval mostly hidden, 0x8000 signed-negative
		runRedundent("IsTileRedundent", IsTileRedundent, sD, fD, upos[pi].x, upos[pi].y, 300);
		runRedundent("IsTileRedundent", IsTileRedundent, sE, fE, upos[pi].x, upos[pi].y, 9);
		runRedundent("IsTileRedundent", IsTileRedundent, sE, fE, upos[pi].x, upos[pi].y, 0x8000);
	}

	if (fails) { printf("%d zstrip_test case(s) FAILED\n", fails); return 1; }
	printf("zstrip_test: all cases passed\n");
	return 0;
}
