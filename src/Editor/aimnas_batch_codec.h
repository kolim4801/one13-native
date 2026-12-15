// Modified 2026-12-14 by the JA2 Native Port contributors: AN94 binary delta codec.
#pragma once
#ifndef AIMNAS_BATCH_CODEC_H
#define AIMNAS_BATCH_CODEC_H

#include <cstdint>
#include <cstring>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "aimnas_deltas.h"
#include "zlib.h"

namespace aimnas_batch_codec {

struct An94TileChunks {
    std::vector<std::pair<uint32_t, int16_t>> heights;
    std::vector<std::pair<uint32_t, uint8_t>> flagsNib;
    std::vector<std::pair<uint32_t, std::vector<std::pair<uint8_t, uint8_t>>>> lands;
    std::vector<std::pair<uint32_t, std::vector<std::pair<uint8_t, uint16_t>>>> objs;
    std::vector<std::pair<uint32_t, std::vector<std::pair<uint8_t, uint8_t>>>> structs;
    std::vector<std::pair<uint32_t, std::vector<std::pair<uint8_t, uint8_t>>>> shadows;
    std::vector<std::pair<uint32_t, std::vector<std::pair<uint8_t, uint8_t>>>> roofs;
    std::vector<std::pair<uint32_t, std::vector<std::pair<uint8_t, uint8_t>>>> onroofs;
    std::vector<std::pair<uint32_t, uint16_t>> rooms;
};

struct An94ExitAdd {
    int32_t gridNo;
    int32_t destGridNo;
    uint8_t x, y, z;
};

struct An94DoorAdd {
    int32_t gridNo;
    uint8_t u8[4];
    int8_t i8[3];
};

struct An94ItemKey {
    int32_t gridNo;
    uint8_t ubLevel;
    uint16_t usItem;
};

struct An94ItemMod {
    int32_t gridNo;
    uint8_t ubLevel;
    uint16_t usItem;
    int8_t bVisible;
    uint8_t ubNonExist;
};

struct An94PlacementKey {
    int32_t gridNo;
    int8_t bTeam;
};

struct An94PlacementMod {
    int32_t gridNo;
    int8_t bTeam;
    std::vector<uint8_t> rawSlice;
};

struct An94ScheduleEntry {
    uint16_t usTime[4];
    int32_t usData1[4];
    int32_t usData2[4];
    uint8_t ubAction[4];
    uint8_t ubScheduleID;
    uint16_t usFlags;
};

struct An94LightEntry {
    int16_t sX, sY;
    uint32_t uiFlags, uiLightType;
    std::string name;
};

struct An94MapRecord {
    std::string name;
    uint8_t mf = 0;

    bool prepCore() const { return (mf & 1) != 0; }
    uint8_t tplId() const { return static_cast<uint8_t>((mf >> 1) & 3); }
    bool bigmapsParent() const { return (mf & 8) != 0; }
    bool bypassBigmaps() const { return (mf & 16) != 0; }

    An94TileChunks tiles;
    uint8_t hf = 0;
    int32_t iTilesetID = 0;
    uint32_t uiFlags = 0;
    int32_t mapGridInfos[6]{};
    uint8_t mapInfoU8[2]{};
    bool hasAmbientValues = false;
    uint8_t ambient[3]{};
    uint8_t lightColor[4]{};

    std::vector<int32_t> exRem;
    std::vector<An94ExitAdd> exAdd;
    std::vector<int32_t> drRem;
    std::vector<An94DoorAdd> drAdd;
    std::vector<An94ItemKey> iRem;
    std::vector<std::vector<uint8_t>> iAdd;
    std::vector<An94ItemMod> iMod;
    std::vector<An94PlacementKey> pRem;
    std::vector<std::vector<uint8_t>> pAdd;
    std::vector<An94PlacementMod> pMod;
    std::vector<An94ScheduleEntry> scRem;
    std::vector<An94ScheduleEntry> scAdd;
    std::vector<An94LightEntry> ltRem;
    std::vector<An94LightEntry> ltAdd;
};

struct An94Container {
    std::vector<An94TileChunks> templates;
    std::vector<An94MapRecord> maps;
};

namespace detail {

class Reader {
public:
    Reader(const uint8_t *data, std::size_t size) : data_(data), size_(size), pos_(0) {}

    std::size_t remaining() const { return size_ - pos_; }
    bool eof() const { return pos_ == size_; }

    void ensure(std::size_t n) const {
        if (n > size_ - pos_) {
            throw std::runtime_error("AN94 unexpected EOF");
        }
    }

    uint8_t readU8() {
        ensure(1);
        return data_[pos_++];
    }

    int8_t readI8() {
        return static_cast<int8_t>(readU8());
    }

    uint16_t readU16() {
        ensure(2);
        const uint16_t v = static_cast<uint16_t>(data_[pos_]) |
                           (static_cast<uint16_t>(data_[pos_ + 1]) << 8);
        pos_ += 2;
        return v;
    }

    int16_t readI16() {
        return static_cast<int16_t>(readU16());
    }

    uint32_t readU32() {
        ensure(4);
        const uint32_t v = static_cast<uint32_t>(data_[pos_]) |
                           (static_cast<uint32_t>(data_[pos_ + 1]) << 8) |
                           (static_cast<uint32_t>(data_[pos_ + 2]) << 16) |
                           (static_cast<uint32_t>(data_[pos_ + 3]) << 24);
        pos_ += 4;
        return v;
    }

    int32_t readI32() {
        return static_cast<int32_t>(readU32());
    }

    std::vector<uint8_t> readBytes(std::size_t n) {
        ensure(n);
        std::vector<uint8_t> out(data_ + pos_, data_ + pos_ + n);
        pos_ += n;
        return out;
    }

    std::string readString(std::size_t n) {
        ensure(n);
        std::string out(reinterpret_cast<const char *>(data_ + pos_), n);
        pos_ += n;
        return out;
    }

    Reader subReader(std::size_t n) {
        ensure(n);
        Reader sub(data_ + pos_, n);
        pos_ += n;
        return sub;
    }

private:
    const uint8_t *data_;
    std::size_t size_;
    std::size_t pos_;
};

inline std::vector<uint8_t> decodeBase85Shards() {
    int inv[256];
    for (int i = 0; i < 256; ++i) {
        inv[i] = -1;
    }
    for (int i = 0; i < 85; ++i) {
        inv[static_cast<uint8_t>(kAimnasB85Alphabet[i])] = i;
    }

    std::size_t totalChars = 0;
    for (std::size_t s = 0; s < kAimnasDeltasShardCount; ++s) {
        totalChars += kAimnasDeltasShards[s].total_chars;
    }

    std::string b85;
    b85.reserve(totalChars);
    for (std::size_t s = 0; s < kAimnasDeltasShardCount; ++s) {
        const AimnasDeltaShard &shard = kAimnasDeltasShards[s];
        for (std::size_t k = 0; k < shard.segment_count; ++k) {
            b85.append(shard.segments[k]);
        }
    }

    std::vector<uint8_t> out;
    out.reserve(kAimnasDeltasZlibSize);

    const std::size_t fullBlocks = b85.size() / 5;
    const std::size_t rem = b85.size() % 5;
    if (rem == 1) {
        throw std::runtime_error("AN94 invalid base85 length");
    }

    std::size_t idx = 0;
    for (std::size_t b = 0; b < fullBlocks; ++b) {
        uint64_t v = 0;
        for (int j = 0; j < 5; ++j) {
            const int d = inv[static_cast<uint8_t>(b85[idx++])];
            if (d < 0) {
                throw std::runtime_error("AN94 invalid base85 character");
            }
            v = v * 85u + static_cast<uint32_t>(d);
        }
        if (v > 0xFFFFFFFFull) {
            throw std::runtime_error("AN94 base85 block overflow");
        }
        out.push_back(static_cast<uint8_t>((v >> 24) & 0xFF));
        out.push_back(static_cast<uint8_t>((v >> 16) & 0xFF));
        out.push_back(static_cast<uint8_t>((v >> 8) & 0xFF));
        out.push_back(static_cast<uint8_t>(v & 0xFF));
    }

    if (rem > 0) {
        uint64_t v = 0;
        for (std::size_t j = 0; j < rem; ++j) {
            const int d = inv[static_cast<uint8_t>(b85[idx++])];
            if (d < 0) {
                throw std::runtime_error("AN94 invalid base85 character");
            }
            v = v * 85u + static_cast<uint32_t>(d);
        }
        for (std::size_t j = rem; j < 5; ++j) {
            v = v * 85u + 84u;
        }
        if (v > 0xFFFFFFFFull) {
            throw std::runtime_error("AN94 base85 block overflow");
        }
        for (std::size_t j = 0; j < rem - 1; ++j) {
            const int shift = static_cast<int>(24 - 8 * j);
            out.push_back(static_cast<uint8_t>((v >> shift) & 0xFF));
        }
    }

    if (out.size() != kAimnasDeltasZlibSize) {
        throw std::runtime_error("AN94 base85 decoded size mismatch");
    }
    return out;
}

inline std::vector<uint32_t> unpackU16Deltas(Reader &r) {
    const uint32_t n = r.readU32();
    std::vector<uint32_t> out;
    out.reserve(n);
    uint32_t cur = 0;
    for (uint32_t i = 0; i < n; ++i) {
        uint32_t d = r.readU16();
        if (d == 0xFFFFu) {
            d = r.readU32();
        }
        if (d > UINT32_MAX - cur) {
            throw std::runtime_error("AN94 delta overflow");
        }
        cur += d;
        out.push_back(cur);
    }
    return out;
}

inline std::vector<uint8_t> rleDec(Reader &r, std::size_t n) {
    std::vector<uint8_t> out;
    out.reserve(n);
    while (out.size() < n) {
        const uint8_t tag = r.readU8();
        if ((tag & 0x80u) != 0) {
            const std::size_t cnt = static_cast<std::size_t>(tag & 0x7Fu) + 3u;
            const uint8_t val = r.readU8();
            if (out.size() + cnt > n) {
                throw std::runtime_error("AN94 invalid RLE repeat");
            }
            out.insert(out.end(), cnt, val);
        } else {
            const std::size_t cnt = static_cast<std::size_t>(tag) + 1u;
            if (out.size() + cnt > n) {
                throw std::runtime_error("AN94 invalid RLE literal");
            }
            r.ensure(cnt);
            for (std::size_t k = 0; k < cnt; ++k) {
                out.push_back(r.readU8());
            }
        }
    }
    return out;
}

inline std::vector<std::pair<uint32_t, std::vector<std::pair<uint8_t, uint8_t>>>> packLand(Reader &r) {
    const std::vector<uint32_t> grids = unpackU16Deltas(r);
    const std::size_t n = grids.size();

    const uint16_t npats = r.readU16();
    struct LandPat {
        uint8_t flags;
        std::vector<uint8_t> types;
    };
    std::vector<LandPat> pats(npats);
    for (uint16_t i = 0; i < npats; ++i) {
        pats[i].flags = r.readU8();
        const uint8_t tlen = r.readU8();
        pats[i].types.resize(tlen);
        for (uint8_t j = 0; j < tlen; ++j) {
            pats[i].types[j] = r.readU8();
        }
    }

    const uint8_t mode = r.readU8();
    std::vector<uint16_t> patIdx(n);
    if (mode == 1) {
        const std::vector<uint8_t> idxBytes = rleDec(r, n);
        for (std::size_t i = 0; i < n; ++i) {
            patIdx[i] = idxBytes[i];
        }
    } else if (mode == 2) {
        for (std::size_t i = 0; i < n; ++i) {
            patIdx[i] = r.readU16();
        }
    } else {
        throw std::runtime_error("AN94 invalid land mode");
    }

    const uint32_t subCnt = r.readU32();
    const std::vector<uint8_t> subs = rleDec(r, subCnt);
    std::size_t subPos = 0;

    std::vector<std::pair<uint32_t, std::vector<std::pair<uint8_t, uint8_t>>>> out;
    out.reserve(n);
    for (std::size_t i = 0; i < n; ++i) {
        if (patIdx[i] >= npats) {
            throw std::runtime_error("AN94 land pattern index out of range");
        }
        const LandPat &pat = pats[patIdx[i]];
        const bool lead00 = (pat.flags & 1) != 0;
        const bool sameSub = (pat.flags & 2) != 0;

        std::vector<std::pair<uint8_t, uint8_t>> land;
        land.reserve(pat.types.size());
        if (sameSub) {
            if (subPos >= subCnt) {
                throw std::runtime_error("AN94 land subindex underflow");
            }
            const uint8_t sub = subs[subPos++];
            for (uint8_t t : pat.types) {
                land.emplace_back(t, sub);
            }
        } else {
            for (uint8_t t : pat.types) {
                if (subPos >= subCnt) {
                    throw std::runtime_error("AN94 land subindex underflow");
                }
                land.emplace_back(t, subs[subPos++]);
            }
        }
        if (lead00 && !land.empty()) {
            land[0] = {0, 0};
        }
        out.emplace_back(grids[i], std::move(land));
    }

    if (subPos != subCnt) {
        throw std::runtime_error("AN94 land subindex count mismatch");
    }
    return out;
}

template <typename SecondT>
inline SecondT readSecond(Reader &r);

template <>
inline uint8_t readSecond<uint8_t>(Reader &r) {
    return r.readU8();
}

template <>
inline uint16_t readSecond<uint16_t>(Reader &r) {
    return r.readU16();
}

template <typename SecondT>
inline std::vector<std::pair<uint32_t, std::vector<std::pair<uint8_t, SecondT>>>> packTuples(Reader &r) {
    const std::vector<uint32_t> grids = unpackU16Deltas(r);
    const std::size_t n = grids.size();

    const uint32_t ntups = r.readU32();
    std::vector<std::vector<std::pair<uint8_t, SecondT>>> tups(ntups);
    for (uint32_t i = 0; i < ntups; ++i) {
        const uint8_t tlen = r.readU8();
        tups[i].reserve(tlen);
        for (uint8_t j = 0; j < tlen; ++j) {
            const uint8_t a = r.readU8();
            const SecondT b = readSecond<SecondT>(r);
            tups[i].emplace_back(a, b);
        }
    }

    const uint8_t mode = r.readU8();
    std::vector<uint16_t> tupIdx(n);
    if (mode == 1) {
        const std::vector<uint8_t> idxBytes = rleDec(r, n);
        for (std::size_t i = 0; i < n; ++i) {
            tupIdx[i] = idxBytes[i];
        }
    } else if (mode == 2) {
        for (std::size_t i = 0; i < n; ++i) {
            tupIdx[i] = r.readU16();
        }
    } else {
        throw std::runtime_error("AN94 invalid tuple mode");
    }

    std::vector<std::pair<uint32_t, std::vector<std::pair<uint8_t, SecondT>>>> out;
    out.reserve(n);
    for (std::size_t i = 0; i < n; ++i) {
        if (tupIdx[i] >= ntups) {
            throw std::runtime_error("AN94 tuple index out of range");
        }
        out.emplace_back(grids[i], tups[tupIdx[i]]);
    }
    return out;
}

inline An94TileChunks readTileChunks(Reader &r) {
    An94TileChunks tc;

    {
        Reader cr = r.subReader(r.readU32());
        const auto grids = unpackU16Deltas(cr);
        const auto lo = rleDec(cr, grids.size());
        const auto hi = rleDec(cr, grids.size());
        tc.heights.reserve(grids.size());
        for (std::size_t i = 0; i < grids.size(); ++i) {
            const uint16_t v = static_cast<uint16_t>(lo[i]) | (static_cast<uint16_t>(hi[i]) << 8);
            tc.heights.emplace_back(grids[i], static_cast<int16_t>(v));
        }
        if (!cr.eof()) {
            throw std::runtime_error("AN94 tile chunk trailing bytes");
        }
    }

    {
        Reader cr = r.subReader(r.readU32());
        const std::vector<uint32_t> grids = unpackU16Deltas(cr);
        const std::vector<uint8_t> vals = rleDec(cr, grids.size());
        tc.flagsNib.reserve(grids.size());
        for (std::size_t i = 0; i < grids.size(); ++i) {
            tc.flagsNib.emplace_back(grids[i], vals[i]);
        }
        if (!cr.eof()) {
            throw std::runtime_error("AN94 tile chunk trailing bytes");
        }
    }

    {
        Reader cr = r.subReader(r.readU32());
        tc.lands = packLand(cr);
        if (!cr.eof()) {
            throw std::runtime_error("AN94 tile chunk trailing bytes");
        }
    }
    {
        Reader cr = r.subReader(r.readU32());
        tc.objs = packTuples<uint16_t>(cr);
        if (!cr.eof()) {
            throw std::runtime_error("AN94 tile chunk trailing bytes");
        }
    }
    {
        Reader cr = r.subReader(r.readU32());
        tc.structs = packTuples<uint8_t>(cr);
        if (!cr.eof()) {
            throw std::runtime_error("AN94 tile chunk trailing bytes");
        }
    }
    {
        Reader cr = r.subReader(r.readU32());
        tc.shadows = packTuples<uint8_t>(cr);
        if (!cr.eof()) {
            throw std::runtime_error("AN94 tile chunk trailing bytes");
        }
    }
    {
        Reader cr = r.subReader(r.readU32());
        tc.roofs = packTuples<uint8_t>(cr);
        if (!cr.eof()) {
            throw std::runtime_error("AN94 tile chunk trailing bytes");
        }
    }
    {
        Reader cr = r.subReader(r.readU32());
        tc.onroofs = packTuples<uint8_t>(cr);
        if (!cr.eof()) {
            throw std::runtime_error("AN94 tile chunk trailing bytes");
        }
    }

    {
        Reader cr = r.subReader(r.readU32());
        const auto grids = unpackU16Deltas(cr);
        const auto lo = rleDec(cr, grids.size());
        const auto hi = rleDec(cr, grids.size());
        tc.rooms.reserve(grids.size());
        for (std::size_t i = 0; i < grids.size(); ++i) {
            const uint16_t v = static_cast<uint16_t>(lo[i]) | (static_cast<uint16_t>(hi[i]) << 8);
            tc.rooms.emplace_back(grids[i], v);
        }
        if (!cr.eof()) {
            throw std::runtime_error("AN94 tile chunk trailing bytes");
        }
    }

    return tc;
}

inline An94ScheduleEntry readScheduleEntry(Reader &r) {
    An94ScheduleEntry e{};
    for (int i = 0; i < 4; ++i) e.usTime[i] = r.readU16();
    for (int i = 0; i < 4; ++i) e.usData1[i] = r.readI32();
    for (int i = 0; i < 4; ++i) e.usData2[i] = r.readI32();
    for (int i = 0; i < 4; ++i) e.ubAction[i] = r.readU8();
    e.ubScheduleID = r.readU8();
    e.usFlags = r.readU16();
    return e;
}

inline An94LightEntry readLightEntry(Reader &r) {
    An94LightEntry e{};
    e.sX = r.readI16();
    e.sY = r.readI16();
    e.uiFlags = r.readU32();
    e.uiLightType = r.readU32();
    const uint8_t nlen = r.readU8();
    e.name = r.readString(nlen);
    return e;
}

} // namespace detail

inline An94Container DecodeAimnasContainer() {
    const std::vector<uint8_t> compressed = detail::decodeBase85Shards();

    std::vector<uint8_t> raw(kAimnasDeltasRawSize);
    uLongf destLen = static_cast<uLongf>(raw.size());
    const int zres = uncompress(raw.data(), &destLen, compressed.data(), static_cast<uLong>(compressed.size()));
    if (zres != Z_OK || destLen != kAimnasDeltasRawSize) {
        throw std::runtime_error("AN94 zlib uncompress failed");
    }

    detail::Reader r(raw.data(), raw.size());

    const std::string magic = r.readString(4);
    if (magic != "AN94") {
        throw std::runtime_error("AN94 invalid magic");
    }
    const uint16_t version = r.readU16();
    if (version != 1) {
        throw std::runtime_error("AN94 unsupported version");
    }
    const uint16_t mapCount = r.readU16();
    if (mapCount != kAimnasDeltasMapCount) {
        throw std::runtime_error("AN94 map count mismatch");
    }
    const uint8_t tplCount = r.readU8();
    if (tplCount != 2) {
        throw std::runtime_error("AN94 template count mismatch");
    }

    An94Container container;
    container.templates.reserve(tplCount);
    for (uint8_t i = 0; i < tplCount; ++i) {
        const uint32_t tplLen = r.readU32();
        detail::Reader tr = r.subReader(tplLen);
        container.templates.push_back(detail::readTileChunks(tr));
        if (!tr.eof()) {
            throw std::runtime_error("AN94 template trailing bytes");
        }
    }

    container.maps.reserve(mapCount);
    for (uint16_t i = 0; i < mapCount; ++i) {
        const uint32_t recLen = r.readU32();
        detail::Reader mr = r.subReader(recLen);

        An94MapRecord rec;
        const uint8_t nameLen = mr.readU8();
        rec.mf = mr.readU8();
        rec.name = mr.readString(nameLen);
        if (rec.name != kAimnasBatchMapNames[i]) {
            throw std::runtime_error("AN94 map name mismatch");
        }

        rec.tiles = detail::readTileChunks(mr);

        rec.hf = mr.readU8();
        if ((rec.hf & 1) != 0) {
            rec.iTilesetID = mr.readI32();
        }
        if ((rec.hf & 2) != 0) {
            rec.uiFlags = mr.readU32();
        }
        if ((rec.hf & 4) != 0) {
            for (int k = 0; k < 6; ++k) rec.mapGridInfos[k] = mr.readI32();
            for (int k = 0; k < 2; ++k) rec.mapInfoU8[k] = mr.readU8();
        }
        if ((rec.hf & 8) != 0) {
            const uint8_t hasAmb = mr.readU8();
            rec.hasAmbientValues = (hasAmb != 0);
            if (rec.hasAmbientValues) {
                for (int k = 0; k < 3; ++k) rec.ambient[k] = mr.readU8();
            }
        }
        if ((rec.hf & 16) != 0) {
            for (int k = 0; k < 4; ++k) rec.lightColor[k] = mr.readU8();
        }

        const uint16_t exRemN = mr.readU16();
        const uint16_t exAddN = mr.readU16();
        rec.exRem.reserve(exRemN);
        for (uint16_t k = 0; k < exRemN; ++k) rec.exRem.push_back(mr.readI32());
        rec.exAdd.reserve(exAddN);
        for (uint16_t k = 0; k < exAddN; ++k) {
            An94ExitAdd e{};
            e.gridNo = mr.readI32();
            e.destGridNo = mr.readI32();
            e.x = mr.readU8();
            e.y = mr.readU8();
            e.z = mr.readU8();
            rec.exAdd.push_back(e);
        }

        const uint16_t drRemN = mr.readU16();
        const uint16_t drAddN = mr.readU16();
        rec.drRem.reserve(drRemN);
        for (uint16_t k = 0; k < drRemN; ++k) rec.drRem.push_back(mr.readI32());
        rec.drAdd.reserve(drAddN);
        for (uint16_t k = 0; k < drAddN; ++k) {
            An94DoorAdd d{};
            d.gridNo = mr.readI32();
            for (int j = 0; j < 4; ++j) d.u8[j] = mr.readU8();
            for (int j = 0; j < 3; ++j) d.i8[j] = mr.readI8();
            rec.drAdd.push_back(d);
        }

        const uint16_t iRemN = mr.readU16();
        const uint16_t iAddN = mr.readU16();
        const uint16_t iModN = mr.readU16();
        rec.iRem.reserve(iRemN);
        for (uint16_t k = 0; k < iRemN; ++k) {
            An94ItemKey ik{};
            ik.gridNo = mr.readI32();
            ik.ubLevel = mr.readU8();
            ik.usItem = mr.readU16();
            rec.iRem.push_back(ik);
        }
        rec.iAdd.reserve(iAddN);
        for (uint16_t k = 0; k < iAddN; ++k) {
            const uint32_t len = mr.readU32();
            rec.iAdd.push_back(mr.readBytes(len));
        }
        rec.iMod.reserve(iModN);
        for (uint16_t k = 0; k < iModN; ++k) {
            An94ItemMod im{};
            im.gridNo = mr.readI32();
            im.ubLevel = mr.readU8();
            im.usItem = mr.readU16();
            im.bVisible = mr.readI8();
            im.ubNonExist = mr.readU8();
            rec.iMod.push_back(im);
        }

        const uint16_t pRemN = mr.readU16();
        const uint16_t pAddN = mr.readU16();
        const uint16_t pModN = mr.readU16();
        rec.pRem.reserve(pRemN);
        for (uint16_t k = 0; k < pRemN; ++k) {
            An94PlacementKey pk{};
            pk.gridNo = mr.readI32();
            pk.bTeam = mr.readI8();
            rec.pRem.push_back(pk);
        }
        rec.pAdd.reserve(pAddN);
        for (uint16_t k = 0; k < pAddN; ++k) {
            const uint32_t len = mr.readU32();
            rec.pAdd.push_back(mr.readBytes(len));
        }
        rec.pMod.reserve(pModN);
        for (uint16_t k = 0; k < pModN; ++k) {
            An94PlacementMod pm{};
            pm.gridNo = mr.readI32();
            pm.bTeam = mr.readI8();
            const uint32_t len = mr.readU32();
            pm.rawSlice = mr.readBytes(len);
            rec.pMod.push_back(std::move(pm));
        }

        const uint16_t scRemN = mr.readU16();
        const uint16_t scAddN = mr.readU16();
        rec.scRem.reserve(scRemN);
        for (uint16_t k = 0; k < scRemN; ++k) rec.scRem.push_back(detail::readScheduleEntry(mr));
        rec.scAdd.reserve(scAddN);
        for (uint16_t k = 0; k < scAddN; ++k) rec.scAdd.push_back(detail::readScheduleEntry(mr));

        const uint16_t ltRemN = mr.readU16();
        const uint16_t ltAddN = mr.readU16();
        rec.ltRem.reserve(ltRemN);
        for (uint16_t k = 0; k < ltRemN; ++k) rec.ltRem.push_back(detail::readLightEntry(mr));
        rec.ltAdd.reserve(ltAddN);
        for (uint16_t k = 0; k < ltAddN; ++k) rec.ltAdd.push_back(detail::readLightEntry(mr));

        if (!mr.eof()) {
            throw std::runtime_error("AN94 map record trailing bytes");
        }
        container.maps.push_back(std::move(rec));
    }

    if (!r.eof()) {
        throw std::runtime_error("AN94 container trailing bytes");
    }
    return container;
}

} // namespace aimnas_batch_codec

#endif // AIMNAS_BATCH_CODEC_H
