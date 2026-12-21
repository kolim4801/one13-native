#ifndef JA2C_ZIP_H
#define JA2C_ZIP_H

#include "ja2c_core.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ZIP Entry representation */
typedef struct {
    char name[JA2C_MAX_PATH];
    uint16_t method;
    uint32_t crc32;
    uint64_t comp_size;
    uint64_t uncomp_size;
    uint64_t local_header_offset;
    uint32_t ext_attr;
    bool is_dir;
    bool is_symlink;
} Ja2ZipEntry;

/* ZIP Archive handle */
typedef struct {
    char path[JA2C_MAX_PATH];
    Ja2ZipEntry* entries;
    size_t count;
} Ja2ZipArchive;

/* Decompress raw DEFLATE stream into allocated buffer */
bool ja2c_inflate_raw(const uint8_t* src, size_t src_len, uint8_t** out_buf,
                       size_t expected_len, char* err, size_t errsz);

/* Open ZIP archive and parse Central Directory */
bool ja2c_zip_open(Ja2ZipArchive* za, const char* path, char* err, size_t errsz);

/* Close ZIP archive and free parsed entries */
void ja2c_zip_close(Ja2ZipArchive* za);

/* Read single uncompressed entry data into allocated buffer */
bool ja2c_zip_read_entry(const Ja2ZipArchive* za, const Ja2ZipEntry* e,
                          uint8_t** out_buf, char* err, size_t errsz);

/* Progress callback for layer extraction */
typedef void (*Ja2ZipExtractCb)(size_t index, size_t total, const char* rel_path, void* userdata);

/* Hash set container for path filtering */
typedef struct {
    char (*hashes)[65];
    size_t count;
} Ja2HashSet;

/* High-level direct-layers ZIP extractor */
bool ja2c_zip_extract_direct_layers(const char* zip_path, const char* dst_dir,
                                     bool block_data_slfs, const Ja2HashSet* base_hashes,
                                     int* files_written_out, Ja2ZipExtractCb cb,
                                     void* userdata, char* err, size_t errsz);

/* Extract entries strictly under subpath (case-insensitive) into dst_dir. */
bool ja2c_zip_extract_subpath(const char* zip_path, const char* subpath,
                              const char* dst_dir, bool block_data_slfs,
                              const Ja2HashSet* base_hashes,
                              int* files_written_out, Ja2ZipExtractCb cb,
                              void* userdata, char* err, size_t errsz);

/* SLF v1/v2 format support functions */

/* Validate SLF archive header (532-byte header, bounds, stride 276/280) */
bool ja2c_slf_valid(const char* slf_path);

/* Extract entry by relative path supporting v1 (276) and v2 (280) stride */
bool ja2c_slf_extract_entry(const char* slf_path, const char* wanted_rel,
                            uint8_t** out_buf, size_t* out_len);

/* Extract IMP face assets (200..219.sti) into destination BigFaces/SmallFaces */
int ja2c_slf_extract_imp_faces(const char* faces_slf_path, const char* dst_impfaces_dir);

/* Decode first subimage (or image) of a Sir-Tech STCI (.sti) buffer into ARGB8888 pixels. */
bool ja2c_sti_decode_first(const uint8_t* data, size_t len, uint32_t bg_argb,
                           uint32_t** out_argb, int* out_w, int* out_h);

#ifdef __cplusplus
}
#endif

#endif /* JA2C_ZIP_H */
