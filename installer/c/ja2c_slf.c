#define _POSIX_C_SOURCE 200809L
#define _FILE_OFFSET_BITS 64

#include "ja2c_zip.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#define SLF_FSEEK(f, off, w) _fseeki64(f, off, w)
#define SLF_FTELL_I64(f) ((int64_t)_ftelli64(f))
#else
#define SLF_FSEEK(f, off, w) fseeko(f, off, w)
#define SLF_FTELL_I64(f) ((int64_t)ftello(f))
#endif

static void normalize_path_slashes(char* p) {
    for (; *p; ++p) if (*p == '\\') *p = '/';
}

static bool read_u32le(FILE* f, uint32_t* val) {
    uint8_t buf[4];
    if (fread(buf, 1, 4, f) != 4) return false;
    *val = (uint32_t)buf[0] | ((uint32_t)buf[1] << 8) | ((uint32_t)buf[2] << 16) | ((uint32_t)buf[3] << 24);
    return true;
}

static bool read_u16le(FILE* f, uint16_t* val) {
    uint8_t buf[2];
    if (fread(buf, 1, 2, f) != 2) return false;
    *val = (uint16_t)buf[0] | ((uint16_t)buf[1] << 8);
    return true;
}

static bool is_unversioned_maps(FILE* f, uint16_t version) {
    char name, mount[6];
    uint16_t sort;
    return version == 0 &&
           SLF_FSEEK(f, 520, SEEK_SET) == 0 && read_u16le(f, &sort) && sort == 0 &&
           SLF_FSEEK(f, 0, SEEK_SET) == 0 && fread(&name, 1, 1, f) == 1 && name == '\0' &&
           SLF_FSEEK(f, 256, SEEK_SET) == 0 && fread(mount, 1, sizeof(mount), f) == sizeof(mount) &&
           memcmp(mount, "maps\\", sizeof(mount)) == 0;
}

static bool get_slf_header(FILE* f, uint64_t fsize, uint32_t* num_entries, uint64_t* dir_start,
                           size_t* stride, bool* unversioned_maps) {
    if (fsize < 532) return false;
    if (SLF_FSEEK(f, 512, SEEK_SET) != 0) return false;
    if (!read_u32le(f, num_entries)) return false;
    if (*num_entries == 0 || *num_entries >= 500000) return false;
    if (SLF_FSEEK(f, 522, SEEK_SET) != 0) return false;
    uint16_t version_raw;
    if (!read_u16le(f, &version_raw)) return false;
    uint16_t ver = (version_raw >> 8) ? (version_raw >> 8) : version_raw;
    /* French GOG Maps.slf has a blank version and the 280-byte directory. */
    *unversioned_maps = is_unversioned_maps(f, version_raw);
    *stride = (ver > 1 || *unversioned_maps) ? 280u : 276u;
    uint64_t dir_bytes = (uint64_t)*num_entries * (uint64_t)*stride;
    if (dir_bytes > fsize - 532) return false;
    *dir_start = fsize - dir_bytes;
    return true;
}

bool ja2c_slf_valid(const char* slf_path) {
    if (!slf_path || !slf_path[0]) return false;
    FILE* f = fopen(slf_path, "rb");
    if (!f) return false;
    if (SLF_FSEEK(f, 0, SEEK_END) != 0) { fclose(f); return false; }
    int64_t ft = SLF_FTELL_I64(f);
    if (ft < 0) { fclose(f); return false; }
    uint64_t fsize = (uint64_t)ft;
    uint32_t num_entries;
    uint64_t dir_start;
    size_t stride;
    bool unversioned_maps;
    if (!get_slf_header(f, fsize, &num_entries, &dir_start, &stride, &unversioned_maps)) { fclose(f); return false; }
    if (SLF_FSEEK(f, dir_start, SEEK_SET) != 0) { fclose(f); return false; }
    for (uint32_t i = 0; i < num_entries; ++i) {
        char ename[257];
        if (fread(ename, 1, 256, f) != 256) { fclose(f); return false; }
        ename[256] = '\0';
        normalize_path_slashes(ename);
        uint32_t offset, length;
        if (!read_u32le(f, &offset) || !read_u32le(f, &length)) { fclose(f); return false; }
        uint8_t state;
        if (fread(&state, 1, 1, f) != 1) { fclose(f); return false; }
        if (SLF_FSEEK(f, stride - 265, SEEK_CUR) != 0) { fclose(f); return false; }
        if (state == 0) {
            if (ename[0] == '\0') { fclose(f); return false; }
            if (strstr(ename, "..") || ename[0] == '/' || strchr(ename, ':')) { fclose(f); return false; }
            /* The French archive header overwrites the start of its first map. */
            if (unversioned_maps && i == 0 && offset == 0 && length >= 532 && length <= dir_start &&
                ja2c_strcasecmp(ename, "A1.DAT") == 0) continue;
            if (offset < 532 || offset > dir_start || length > dir_start - offset) { fclose(f); return false; }
        } else if (state != 1 && state != 0xfe && state != 0xff) { fclose(f); return false; }
    }
    fclose(f);
    return true;
}

bool ja2c_slf_extract_entry(const char* slf_path, const char* wanted_rel, uint8_t** out_buf, size_t* out_len) {
    if (out_buf) *out_buf = NULL;
    if (out_len) *out_len = 0;
    if (!slf_path || !slf_path[0] || !out_buf || !wanted_rel) return false;
    FILE* f = fopen(slf_path, "rb");
    if (!f) return false;
    if (SLF_FSEEK(f, 0, SEEK_END) != 0) { fclose(f); return false; }
    int64_t ft = SLF_FTELL_I64(f);
    if (ft < 0) { fclose(f); return false; }
    uint64_t fsize = (uint64_t)ft;
    uint32_t num_entries;
    uint64_t dir_start;
    size_t stride;
    bool unversioned_maps;
    if (!get_slf_header(f, fsize, &num_entries, &dir_start, &stride, &unversioned_maps)) { fclose(f); return false; }

    char want[257];
    snprintf(want, sizeof(want), "%s", wanted_rel);
    normalize_path_slashes(want);
    char* wptr = want;
    while (wptr[0] == '.' && wptr[1] == '/') wptr += 2;

    bool have_exact = false, have_base = false;
    uint32_t exact_off = 0, exact_len = 0, base_off = 0, base_len = 0;
    bool want_has_slash = (strchr(wptr, '/') != NULL);

    if (SLF_FSEEK(f, dir_start, SEEK_SET) != 0) { fclose(f); return false; }
    for (uint32_t i = 0; i < num_entries; ++i) {
        char ename[257];
        if (fread(ename, 1, 256, f) != 256) break;
        ename[256] = '\0';
        normalize_path_slashes(ename);
        uint32_t offset, length;
        if (!read_u32le(f, &offset) || !read_u32le(f, &length)) break;
        uint8_t state;
        if (fread(&state, 1, 1, f) != 1) break;
        if (SLF_FSEEK(f, stride - 265, SEEK_CUR) != 0) break;
        if (state == 0) {
            if (ja2c_strcasecmp(ename, wptr) == 0) {
                have_exact = true; exact_off = offset; exact_len = length;
                break;
            }
            if (!want_has_slash && !have_base) {
                const char* bn = ja2c_basename(ename);
                if (ja2c_strcasecmp(bn, wptr) == 0) {
                    have_base = true; base_off = offset; base_len = length;
                }
            }
        }
    }

    uint32_t offset = 0, length = 0;
    bool found = false;
    if (have_exact) { offset = exact_off; length = exact_len; found = true; }
    else if (have_base) { offset = base_off; length = base_len; found = true; }

    if (found) {
        if (offset >= 532 && offset <= dir_start && length <= (dir_start - offset) && length <= 256*1024*1024) {
            *out_buf = malloc(length ? length : 1);
            if (!*out_buf) { fclose(f); return false; }
            if (SLF_FSEEK(f, offset, SEEK_SET) != 0) { free(*out_buf); *out_buf = NULL; fclose(f); return false; }
            if (length > 0 && fread(*out_buf, 1, length, f) != length) { free(*out_buf); *out_buf = NULL; fclose(f); return false; }
            if (out_len) *out_len = length;
            fclose(f);
            return true;
        }
    }
    fclose(f);
    return false;
}

int ja2c_slf_extract_imp_faces(const char* faces_slf_path, const char* dst_impfaces_dir) {
    if (!faces_slf_path || !faces_slf_path[0]) return 0;
    FILE* f = fopen(faces_slf_path, "rb");
    if (!f) return 0;
    if (SLF_FSEEK(f, 0, SEEK_END) != 0) { fclose(f); return 0; }
    int64_t ft = SLF_FTELL_I64(f);
    if (ft < 0) { fclose(f); return 0; }
    uint64_t fsize = (uint64_t)ft;
    uint32_t num_entries;
    uint64_t dir_start;
    size_t stride;
    bool unversioned_maps;
    if (!get_slf_header(f, fsize, &num_entries, &dir_start, &stride, &unversioned_maps)) { fclose(f); return 0; }
    int extracted = 0;
    if (SLF_FSEEK(f, dir_start, SEEK_SET) != 0) { fclose(f); return 0; }
    for (uint32_t i = 0; i < num_entries; ++i) {
        char ename[257];
        if (fread(ename, 1, 256, f) != 256) break;
        ename[256] = '\0';
        normalize_path_slashes(ename);
        uint32_t offset, length;
        if (!read_u32le(f, &offset) || !read_u32le(f, &length)) break;
        uint8_t state;
        if (fread(&state, 1, 1, f) != 1) break;
        if (SLF_FSEEK(f, stride - 265, SEEK_CUR) != 0) break;
        if (state == 0 && !strstr(ename, "..") && ename[0] != '/' && !strchr(ename, ':')) {
            char* bn = (char*)ja2c_basename(ename);
            if (strlen(bn) == 7 && ja2c_strcasecmp(bn + 3, ".sti") == 0 && bn[0] == '2' && (bn[1] == '0' || bn[1] == '1') && bn[2] >= '0' && bn[2] <= '9') {
                if (offset >= 532 && offset <= dir_start && length <= dir_start - offset && length <= 64u * 1024u * 1024u) {
                    char out_path[JA2C_MAX_PATH];
                    ja2c_ci_dst(dst_impfaces_dir, ename, out_path, sizeof(out_path));
                    if (!ja2c_file_exists(out_path)) {
                        char dir[JA2C_MAX_PATH];
                        ja2c_parent_dir(dir, sizeof(dir), out_path);
                        ja2c_mkdir_p(dir);
                        uint8_t* buf = malloc(length ? length : 1);
                        if (buf) {
                            int64_t pft = SLF_FTELL_I64(f);
                            if (pft >= 0) {
                                uint64_t pos = (uint64_t)pft;
                                if (SLF_FSEEK(f, offset, SEEK_SET) == 0) {
                                    if (fread(buf, 1, length, f) == length) {
                                        if (ja2c_write_file_atomic(out_path, buf, length)) extracted++;
                                    }
                                }
                                (void)SLF_FSEEK(f, pos, SEEK_SET);
                            }
                            free(buf);
                        }
                    }
                }
            }
        }
    }
    fclose(f);
    return extracted;
}

static uint16_t sti_u16le(const uint8_t* p) {
    return (uint16_t)((uint16_t)p[0] | ((uint16_t)p[1] << 8));
}
static uint32_t sti_u32le(const uint8_t* p) {
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}
static uint8_t sti_mask_u8(uint32_t val, uint32_t mask) {
    if (mask == 0) return 0;
    uint32_t m = mask;
    int shift = 0;
    while ((m & 1u) == 0u) { m >>= 1; shift++; }
    uint32_t v = (val & mask) >> shift;
    if (m == 0) return 0;
    return (uint8_t)((v * 255u) / m);
}

bool ja2c_sti_decode_first(const uint8_t* data, size_t len, uint32_t bg_argb, uint32_t** out_argb, int* out_w, int* out_h) {
    if (!data || len < 64 || !out_argb || !out_w || !out_h) {
        if (out_argb) *out_argb = NULL;
        if (out_w) *out_w = 0;
        if (out_h) *out_h = 0;
        return false;
    }
    if (memcmp(data, "STCI", 4) != 0) return false;
    uint32_t tr_val = sti_u32le(data + 12);
    uint32_t flags = sti_u32le(data + 16);
    uint16_t hdr_h = sti_u16le(data + 20);
    uint16_t hdr_w = sti_u16le(data + 22);
    uint8_t depth = data[44];
    if (flags & 0x10u) return false;

    if (flags & 0x08u) {
        if (depth != 8) return false;
        uint32_t ncol = sti_u32le(data + 24);
        uint16_t nsub = sti_u16le(data + 28);
        if (ncol < 1 || ncol > 256 || 64 + (size_t)ncol * 3u > len) return false;
        uint32_t pal[256];
        for (uint32_t i = 0; i < 256; i++) pal[i] = bg_argb;
        for (uint32_t i = 0; i < ncol; i++) {
            const uint8_t* p = data + 64 + i * 3;
            pal[i] = 0xFF000000u | ((uint32_t)p[0] << 16) | ((uint32_t)p[1] << 8) | (uint32_t)p[2];
        }
        if (flags & 0x20u) {
            if (nsub < 1 || 64 + (size_t)ncol * 3u + (size_t)nsub * 16u > len) return false;
            size_t sub_base = 64 + (size_t)ncol * 3u;
            uint32_t d_off = sti_u32le(data + sub_base);
            uint32_t d_len = sti_u32le(data + sub_base + 4);
            uint16_t h = sti_u16le(data + sub_base + 12);
            uint16_t w = sti_u16le(data + sub_base + 14);
            if (w == 0) w = hdr_w;
            if (h == 0) h = hdr_h;
            if (w == 0 || h == 0 || w > 512 || h > 512) return false;
            size_t pix_start = sub_base + (size_t)nsub * 16u + (size_t)d_off;
            if (pix_start > len || d_len > len - pix_start) return false;
            uint32_t* out = malloc((size_t)w * h * 4);
            if (!out) return false;
            for (int i = 0; i < w * h; i++) out[i] = bg_argb;
            const uint8_t* p = data + pix_start;
            const uint8_t* pend = p + d_len;
            uint32_t x = 0;
            int y = 0;
            while (p < pend && y < h) {
                uint8_t b = *p++;
                if (b == 0) { x = 0; y++; }
                else if (b & 0x80u) {
                    uint32_t skip = (uint32_t)(b & 0x7Fu);
                    x = (x < (uint32_t)w && skip < (uint32_t)w - x) ? (x + skip) : (uint32_t)w;
                } else {
                    uint8_t run = b & 0x7Fu;
                    if ((size_t)(pend - p) < run) { free(out); return false; }
                    for (uint8_t i = 0; i < run; i++) {
                        if (x < (uint32_t)w) { out[y * w + (int)x] = pal[*p]; x++; }
                        p++;
                    }
                }
            }
            *out_argb = out; *out_w = w; *out_h = h; return true;
        } else {
            if (hdr_w == 0 || hdr_h == 0 || hdr_w > 512 || hdr_h > 512) return false;
            size_t pix_off = 64 + (size_t)ncol * 3u;
            size_t npix = (size_t)hdr_w * hdr_h;
            if (pix_off + npix > len) return false;
            uint32_t* out = malloc(npix * 4);
            if (!out) return false;
            for (size_t i = 0; i < npix; i++) {
                uint8_t cidx = data[pix_off + i];
                if ((flags & 0x01u) && cidx == (uint8_t)(tr_val & 0xFFu)) out[i] = bg_argb;
                else out[i] = pal[cidx];
            }
            *out_argb = out; *out_w = hdr_w; *out_h = hdr_h; return true;
        }
    } else if (flags & 0x04u) {
        if (hdr_w == 0 || hdr_h == 0 || hdr_w > 512 || hdr_h > 512) return false;
        size_t npix = (size_t)hdr_w * hdr_h;
        if (depth == 16) {
            if (64 + npix * 2 > len) return false;
            uint32_t r_m = sti_u32le(data + 24), g_m = sti_u32le(data + 28), b_m = sti_u32le(data + 32);
            uint32_t* out = malloc(npix * 4);
            if (!out) return false;
            for (size_t i = 0; i < npix; i++) {
                uint16_t v = sti_u16le(data + 64 + i * 2);
                if ((flags & 0x01u) && v == (uint16_t)(tr_val & 0xFFFFu)) out[i] = bg_argb;
                else {
                    uint8_t r = sti_mask_u8(v, r_m), g = sti_mask_u8(v, g_m), b = sti_mask_u8(v, b_m);
                    out[i] = 0xFF000000u | ((uint32_t)r << 16) | ((uint32_t)g << 8) | (uint32_t)b;
                }
            }
            *out_argb = out; *out_w = hdr_w; *out_h = hdr_h; return true;
        } else if (depth == 24) {
            if (64 + npix * 3 > len) return false;
            uint32_t* out = malloc(npix * 4);
            if (!out) return false;
            for (size_t i = 0; i < npix; i++) {
                const uint8_t* p = data + 64 + i * 3;
                uint32_t bgr_u24 = (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16);
                if ((flags & 0x01u) && bgr_u24 == (tr_val & 0xFFFFFFu)) out[i] = bg_argb;
                else out[i] = 0xFF000000u | ((uint32_t)p[2] << 16) | ((uint32_t)p[1] << 8) | (uint32_t)p[0];
            }
            *out_argb = out; *out_w = hdr_w; *out_h = hdr_h; return true;
        }
    }
    return false;
}
