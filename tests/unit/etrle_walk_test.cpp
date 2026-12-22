// Unit test for src/platform/ja2_etrle.h: random well-formed ETRLE images, every clip window,
// compared against decode-full-image-then-crop. Own code. Build: c++ -std=c++14 -I src/platform
#include "ja2_etrle.h"
#include <cstdio>
#include <cstdlib>
#include <vector>
int main()
{
	srand(1234); int fails = 0, cases = 0;
	{
		// Oversized opaque and transparent runs must not escape the row, and
		// zero-valued literals in discarded runs must not end the row early.
		const uint8_t enc[] = {5, 1, 2, 0, 4, 5, 2, 0, 7, 0,
		                       0x85, 2, 0, 8, 0, 2, 9, 10, 0};
		int out[3][3] = {};
		ja2_etrle_walk_unclipped_runs(enc, 3, 3, [&](int32_t r, int32_t c, const uint8_t* src, int32_t n) {
			if (r < 0 || r >= 3 || c < 0 || n < 0 || c + n > 3) { ++fails; return; }
			for (int i = 0; i < n; ++i) out[r][c + i] = src[i];
		});
		if (out[0][0] != 1 || out[0][1] != 2 || out[0][2] != 0 ||
		    out[1][0] != 0 || out[1][1] != 0 || out[1][2] != 0 ||
		    out[2][0] != 9 || out[2][1] != 10 || out[2][2] != 0) ++fails;
		++cases;
	}
	for (int img = 0; img < 300; ++img)
	{
		int w = 1 + rand() % 40, h = 1 + rand() % 12;
		std::vector<int> full(w * h, -1); std::vector<uint8_t> enc;
		for (int y = 0; y < h; ++y)
		{
			int x = 0;
			while (x < w)
			{
				int n = 1 + rand() % std::min(w - x, 127);
				if (rand() & 1) enc.push_back(0x80 | n);
				else { enc.push_back(n); for (int i = 0; i < n; ++i) { uint8_t v = 1 + rand() % 255; enc.push_back(v); full[y * w + x + i] = v; } }
				x += n;
			}
			enc.push_back(0);
		}
		for (int t = 0; t < h; ++t) for (int b = 0; t + b < h; ++b) for (int l = 0; l < w; ++l) for (int rr = 0; l + rr < w; rr += 3)
		{
			int len = w - l - rr, ht = h - t - b; std::vector<int> out(len * ht, -1);
			ja2_etrle_walk(enc.data(), t, l, len, ht, [&](int32_t r, int32_t c, uint8_t i) {
				if (r < 0 || r >= ht || c < 0 || c >= len) { ++fails; return; } out[r * len + c] = i; });
			for (int y = 0; y < ht; ++y) for (int x = 0; x < len; ++x) if (out[y * len + x] != full[(y + t) * w + x + l]) { ++fails; }
			++cases;
		}
	}
	printf("%d cases, %d mismatches\n", cases, fails);
	return fails != 0;
}
