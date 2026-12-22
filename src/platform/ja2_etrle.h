// ja2_etrle.h - portable ETRLE (8-bit run-length) row walker used by the C++ ports of the
// x86 inline-asm blitters (D-016/D-017). Own code.
//
// ETRLE row encoding: byte b; b & 0x80 -> (b & 0x7f) transparent pixels; b == 0 -> end of row;
// otherwise b opaque pixel indices follow. The walker reproduces the clipping logic of the asm
// blitters (TopSkip rows parsed and skipped, LeftSkip pixels skipped, BlitLength pixels blitted,
// rest of the row consumed run-aware up to the 0 end-of-row byte, BlitHeight rows).
#ifndef JA2_ETRLE_H
#define JA2_ETRLE_H
#include <stdint.h>

// op(row, col, index): every opaque source pixel inside the window; row/col are relative to
// the clipped destination origin (row 0 = first visible row, col 0 = first visible column).
// trans(row, col, count): optional, every transparent run inside the window.
struct ja2_etrle_no_trans { void operator()(int32_t, int32_t, int32_t) const {} };

template <class Op, class Trans = ja2_etrle_no_trans>
inline void ja2_etrle_walk(const uint8_t* src, int32_t topSkip, int32_t leftSkip, int32_t blitLength,
                           int32_t blitHeight, Op op, Trans trans = Trans())
{
	for (int32_t t = 0; t < topSkip; )
	{
		uint8_t c = *src++;
		if (c & 0x80) continue;
		if (c == 0) { ++t; continue; }
		src += c;
	}
	for (int32_t row = 0; row < blitHeight; ++row)
	{
		int32_t skip = leftSkip, budget = blitLength, col = 0;
		int32_t pendOpaque = 0, pendTrans = 0;
		while (skip > 0)
		{
			uint8_t c = *src++;
			int32_t n = c & 0x7f;
			if (c & 0x80) { if (n <= skip) skip -= n; else { pendTrans = n - skip; skip = 0; } }
			else if (c == 0) { --src; break; }
			else if (n <= skip) { src += n; skip -= n; }
			else { src += skip; pendOpaque = n - skip; skip = 0; }
		}
		auto opaque = [&](int32_t n) {
			int32_t b = n < budget ? n : budget;
			for (int32_t i = 0; i < b; ++i) op(row, col + i, src[i]);
			col += b; budget -= b; src += n;
		};
		auto transparent = [&](int32_t n) {
			int32_t b = n < budget ? n : budget;
			if (b) trans(row, col, b);
			col += b; budget -= b;
		};
		if (pendOpaque) opaque(pendOpaque);
		else if (pendTrans) transparent(pendTrans);
		while (budget > 0)
		{
			uint8_t c = *src++;
			if (c & 0x80) transparent(c & 0x7f);
			else if (c == 0) { --src; break; }
			else opaque(c);
		}
		// Rest of the row up to and including the end-of-row byte. Run-aware like the
		// TopSkip loop: the asm byte-scanned here (RSLoop1: or al,al / jnz), which desyncs
		// on 0x00 data bytes inside right-clipped literal runs — pinned by the zero-literal
		// s8z sprites in tests/unit/blit_test.cpp.
		for (;;) { uint8_t c = *src++; if (c & 0x80) continue; if (c == 0) break; src += c; }
	}
}

template <class Op, class Trans = ja2_etrle_no_trans>
inline void ja2_etrle_walk_runs(const uint8_t* src, int32_t topSkip, int32_t leftSkip, int32_t blitLength,
                           int32_t blitHeight, Op op, Trans trans = Trans())
{
	for (int32_t t = 0; t < topSkip; )
	{
		uint8_t c = *src++;
		if (c & 0x80) continue;
		if (c == 0) { ++t; continue; }
		src += c;
	}
	for (int32_t row = 0; row < blitHeight; ++row)
	{
		int32_t skip = leftSkip, budget = blitLength, col = 0;
		int32_t pendOpaque = 0, pendTrans = 0;
		while (skip > 0)
		{
			uint8_t c = *src++;
			int32_t n = c & 0x7f;
			if (c & 0x80) { if (n <= skip) skip -= n; else { pendTrans = n - skip; skip = 0; } }
			else if (c == 0) { --src; break; }
			else if (n <= skip) { src += n; skip -= n; }
			else { src += skip; pendOpaque = n - skip; skip = 0; }
		}
		auto opaque = [&](int32_t n) {
			int32_t b = n < budget ? n : budget;
			if (b) op(row, col, src, b);
			col += b; budget -= b; src += n;
		};
		auto transparent = [&](int32_t n) {
			int32_t b = n < budget ? n : budget;
			if (b) trans(row, col, b);
			col += b; budget -= b;
		};
		if (pendOpaque) opaque(pendOpaque);
		else if (pendTrans) transparent(pendTrans);
		while (budget > 0)
		{
			uint8_t c = *src++;
			if (c & 0x80) transparent(c & 0x7f);
			else if (c == 0) { --src; break; }
			else opaque(c);
		}
		// Rest of the row up to and including the end-of-row byte. Run-aware like the
		// TopSkip loop: the asm byte-scanned here (RSLoop1: or al,al / jnz), which desyncs
		// on 0x00 data bytes inside right-clipped literal runs — pinned by the zero-literal
		// s8z sprites in tests/unit/blit_test.cpp.
		for (;;) { uint8_t c = *src++; if (c & 0x80) continue; if (c == 0) break; src += c; }
	}
}

// Unclipped rows: opaque callbacks are bounded by the destination row width.
template <class Op>
inline void ja2_etrle_walk_unclipped_runs(const uint8_t* src, int32_t blitLength, int32_t blitHeight, Op op)
{
	for (int32_t row = 0; row < blitHeight; ++row)
	{
		int32_t col = 0, budget = blitLength;
		while (budget > 0)
		{
			uint8_t c = *src++;
			if (c == 0) { --src; break; }
			if (c & 0x80) { int32_t n = c & 0x7f; int32_t b = n < budget ? n : budget; col += b; budget -= b; }
			else { int32_t b = c < budget ? c : budget; if (b) op(row, col, src, b); src += c; col += b; budget -= b; }
		}
		for (;;) { uint8_t c = *src++; if (c & 0x80) continue; if (c == 0) break; src += c; }
	}
}

// Per-column z levels of a multi-z (z-strip) object row, reproducing the asm of
// Blt8BPPDataTo16BPPBufferTransZIncClip & co.: the level changes every 20 columns
// (first change after startCols) by +/-delta according to the signed bytes in zchange.
inline void ja2_zstrip_cols(uint16_t startLevel, uint16_t startCols, uint16_t startIndex, const int8_t* zchange,
                            int32_t n, uint16_t delta, uint16_t* out)
{
	uint16_t z = startLevel, togo = startCols, idx = startIndex;
	for (int32_t c = 0; c < n; ++c)
	{
		out[c] = z;
		if (c + 1 < n && --togo == 0)
		{
			int8_t d = zchange[idx++];
			if (d > 0) z = (uint16_t)(z + delta); else if (d < 0) z = (uint16_t)(z - delta);
			togo = 20;
		}
	}
}
#endif
