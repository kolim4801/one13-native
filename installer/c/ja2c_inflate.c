#include "ja2c_zip.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

typedef struct {
    const uint8_t* data;
    size_t size;
    size_t byte_pos;
    uint32_t bit_buf;
    int bit_cnt;
} Ja2BitStream;

static bool refill(Ja2BitStream* bs, int needed) {
    while (bs->bit_cnt < needed) {
        if (bs->byte_pos >= bs->size) return false;
        bs->bit_buf |= ((uint32_t)bs->data[bs->byte_pos++] << bs->bit_cnt);
        bs->bit_cnt += 8;
    }
    return true;
}

static uint32_t read_bits(Ja2BitStream* bs, int count) {
    if (count == 0) return 0;
    if (!refill(bs, count)) return (uint32_t)-1;
    uint32_t val = bs->bit_buf & ((1u << count) - 1u);
    bs->bit_buf >>= count;
    bs->bit_cnt -= count;
    return val;
}

typedef struct {
    uint16_t counts[16];
    uint16_t symbols[288];
} Ja2Huffman;

static bool build_huffman(Ja2Huffman* h, const uint8_t* lengths, size_t num_symbols) {
    memset(h->counts, 0, sizeof(h->counts));
    for (size_t i = 0; i < num_symbols; ++i) {
        if (lengths[i] > 15) return false;
        h->counts[lengths[i]]++;
    }
    h->counts[0] = 0;

    int left = 1;
    for (int bits = 1; bits <= 15; ++bits) {
        left <<= 1;
        left -= (int)h->counts[bits];
        if (left < 0) return false;
    }

    uint16_t offsets[16];
    offsets[1] = 0;
    for (int bits = 1; bits < 15; ++bits) {
        offsets[bits + 1] = (uint16_t)(offsets[bits] + h->counts[bits]);
    }

    for (size_t i = 0; i < num_symbols; ++i) {
        if (lengths[i] != 0) {
            h->symbols[offsets[lengths[i]]++] = (uint16_t)i;
        }
    }
    return true;
}

static bool grow_out(uint8_t** out, size_t* cap, size_t needed) {
    if (needed > 512u * 1024u * 1024u) return false;
    if (needed <= *cap) return true;
    size_t new_cap = *cap > 0 ? *cap * 2 : 4096;
    while (new_cap < needed) {
        if (new_cap > SIZE_MAX / 2) {
            new_cap = needed;
            break;
        }
        new_cap *= 2;
    }
    if (new_cap > 512u * 1024u * 1024u) new_cap = 512u * 1024u * 1024u;
    uint8_t* n = realloc(*out, new_cap);
    if (!n) return false;
    *out = n;
    *cap = new_cap;
    return true;
}

static int decode_huffman(const Ja2Huffman* h, Ja2BitStream* bs) {
    int code = 0;
    int first = 0;
    int index = 0;
    for (int bits = 1; bits <= 15; ++bits) {
        if (!refill(bs, 1)) return -1;
        code |= (int)(bs->bit_buf & 1u);
        bs->bit_buf >>= 1;
        bs->bit_cnt -= 1;
        int count = (int)h->counts[bits];
        if (code - count < first) {
            return h->symbols[(size_t)(index + (code - first))];
        }
        index += count;
        first += count;
        first <<= 1;
        code <<= 1;
    }
    return -1;
}

bool ja2c_inflate_raw(const uint8_t* src, size_t src_len, uint8_t** out_buf,
                      size_t expected_len, char* err, size_t errsz) {
    *out_buf = NULL;
    if (expected_len > 512u * 1024u * 1024u) {
        if (err && errsz > 0) snprintf(err, errsz, "Invalid expected length");
        return false;
    }
    size_t cap = expected_len > 0 ? expected_len : 4096;
    uint8_t* out = (uint8_t*)malloc(cap);
    if (!out) {
        if (err && errsz > 0) snprintf(err, errsz, "Out of memory");
        return false;
    }
    size_t pos = 0;

    Ja2BitStream bs = {src, src_len, 0, 0, 0};
    bool final_block = false;

    static const uint16_t len_base[29] = {3,4,5,6,7,8,9,10,11,13,15,17,19,23,27,31,35,43,51,59,67,83,99,115,131,163,195,227,258};
    static const uint8_t len_extra[29] = {0,0,0,0,0,0,0,0,1,1,1,1,2,2,2,2,3,3,3,3,4,4,4,4,5,5,5,5,0};
    static const uint16_t dist_base[30] = {1,2,3,4,5,7,9,13,17,25,33,49,65,97,129,193,257,385,513,769,1025,1537,2049,3073,4097,6145,8193,12289,16385,24577};
    static const uint8_t dist_extra[30] = {0,0,0,0,1,1,2,2,3,3,4,4,5,5,6,6,7,7,8,8,9,9,10,10,11,11,12,12,13,13};

    while (!final_block) {
        uint32_t bfinal = read_bits(&bs, 1);
        uint32_t btype = read_bits(&bs, 2);
        if (bfinal == (uint32_t)-1 || btype == (uint32_t)-1) {
            if (err && errsz > 0) snprintf(err, errsz, "Corrupt block header");
            free(out); return false;
        }
        final_block = (bfinal != 0);

        if (btype == 0) {
            bs.byte_pos -= (size_t)(bs.bit_cnt / 8); bs.bit_buf = 0; bs.bit_cnt = 0;
            if (bs.byte_pos + 4 > bs.size) goto err_out;
            uint16_t len = (uint16_t)(src[bs.byte_pos] | (src[bs.byte_pos + 1] << 8));
            uint16_t nlen = (uint16_t)(src[bs.byte_pos + 2] | (src[bs.byte_pos + 3] << 8));
            bs.byte_pos += 4;
            if ((uint32_t)len + nlen != UINT16_MAX) goto err_out;
            if (bs.byte_pos + len > bs.size) goto err_out;
            if (!grow_out(&out, &cap, pos + len)) goto err_out;
            memcpy(out + pos, src + bs.byte_pos, len);
            pos += len; bs.byte_pos += len;
        } else if (btype == 1 || btype == 2) {
            Ja2Huffman lit_dec, dist_dec;
            if (btype == 1) {
                uint8_t lens[288];
                for (int i=0; i<144; ++i) lens[i] = 8;
                for (int i=144; i<256; ++i) lens[i] = 9;
                for (int i=256; i<280; ++i) lens[i] = 7;
                for (int i=280; i<288; ++i) lens[i] = 8;
                if (!build_huffman(&lit_dec, lens, 288)) goto err_out;
                uint8_t dlens[32];
                memset(dlens, 5, 32);
                if (!build_huffman(&dist_dec, dlens, 32)) goto err_out;
            } else {
                uint32_t hlit = read_bits(&bs, 5);
                uint32_t hdist = read_bits(&bs, 5);
                uint32_t hclen = read_bits(&bs, 4);
                if (hlit == (uint32_t)-1 || hdist == (uint32_t)-1 || hclen == (uint32_t)-1) goto err_out;
                hlit += 257; hdist += 1; hclen += 4;
                if (hlit > 286 || hdist > 32 || hclen > 19) goto err_out;
                uint8_t clens[19] = {0};
                static const uint8_t cl_order[] = {16,17,18,0,8,7,9,6,10,5,11,4,12,3,13,2,14,1,15};
                for (uint32_t i=0; i<hclen; ++i) {
                    uint32_t val = read_bits(&bs, 3);
                    if (val == (uint32_t)-1) goto err_out;
                    clens[cl_order[i]] = (uint8_t)val;
                }
                Ja2Huffman cl_dec;
                if (!build_huffman(&cl_dec, clens, 19)) goto err_out;
                uint8_t lens[320] = {0};
                uint32_t i = 0;
                while (i < hlit + hdist) {
                    int sym = decode_huffman(&cl_dec, &bs);
                    if (sym < 0) goto err_out;
                    if (sym < 16) lens[i++] = (uint8_t)sym;
                    else {
                        uint32_t count = 0; int len = 0;
                        if (sym == 16) {
                            if (i == 0) goto err_out;
                            uint32_t val = read_bits(&bs, 2);
                            if (val == (uint32_t)-1) goto err_out;
                            count = val + 3; len = (int)lens[i-1];
                        } else if (sym == 17) {
                            uint32_t val = read_bits(&bs, 3);
                            if (val == (uint32_t)-1) goto err_out;
                            count = val + 3; len = 0;
                        } else {
                            uint32_t val = read_bits(&bs, 7);
                            if (val == (uint32_t)-1) goto err_out;
                            count = val + 11; len = 0;
                        }
                        if (count + i > hlit + hdist) goto err_out;
                        while (count--) lens[i++] = (uint8_t)len;
                    }
                }
                if (!build_huffman(&lit_dec, lens, hlit)) goto err_out;
                if (!build_huffman(&dist_dec, lens + hlit, hdist)) goto err_out;
            }
            while (true) {
                int sym = decode_huffman(&lit_dec, &bs);
                if (sym < 0 || sym > 285) goto err_out;
                if (sym < 256) {
                    if (!grow_out(&out, &cap, pos + 1)) goto err_out;
                    out[pos++] = (uint8_t)sym;
                } else if (sym == 256) break;
                else {
                    sym -= 257;
                    uint32_t len_extra_bits = read_bits(&bs, len_extra[sym]);
                    if (len_extra_bits == (uint32_t)-1) goto err_out;
                    int len = len_base[sym] + (int)len_extra_bits;
                    int dsym = decode_huffman(&dist_dec, &bs);
                    if (dsym < 0 || dsym >= 30) goto err_out;
                    uint32_t dist_extra_bits = read_bits(&bs, dist_extra[dsym]);
                    if (dist_extra_bits == (uint32_t)-1) goto err_out;
                    int dist = dist_base[dsym] + (int)dist_extra_bits;
                    if ((size_t)dist == 0 || (size_t)dist > pos) goto err_out;
                    if (!grow_out(&out, &cap, pos + len)) goto err_out;
                    while (len--) { out[pos] = out[pos - dist]; pos++; }
                }
            }
        } else {
            err_out:
            if (err && errsz > 0) snprintf(err, errsz, "Invalid block type or data");
            free(out); *out_buf = NULL; return false;
        }
    }
    if (pos != expected_len) {
        if (err && errsz > 0) snprintf(err, errsz, "Data length mismatch");
        free(out); *out_buf = NULL; return false;
    }
    *out_buf = out;
    return true;
}
