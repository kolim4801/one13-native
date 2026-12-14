// Modified 2026-12-13 by the JA2 Native Port contributors: embedded AIMNAS 94-map delta data.
#ifndef AIMNAS_DELTAS_H
#define AIMNAS_DELTAS_H

#include <cstddef>

struct AimnasDeltaShard {
    const char *const *segments;
    std::size_t segment_count;
    std::size_t total_chars;
};

extern const AimnasDeltaShard kAimnasDeltaShard01;
extern const AimnasDeltaShard kAimnasDeltaShard02;
extern const AimnasDeltaShard kAimnasDeltaShard03;

static const std::size_t kAimnasDeltasShardCount = 3;
static const AimnasDeltaShard kAimnasDeltasShards[3] = {kAimnasDeltaShard01, kAimnasDeltaShard02, kAimnasDeltaShard03};
static const std::size_t kAimnasDeltasRawSize = 14773932u;
static const std::size_t kAimnasDeltasZlibSize = 3011832u;
static const std::size_t kAimnasDeltasMapCount = 94u;
static const char kAimnasB85Alphabet[] = "!#$%&()*+-0123456789;<=>@ABCDEFGHIJKLMNOPQRSTUVWXYZ[]^_abcdefghijklmnopqrstuvwxyz{|}~";

static const char *const kAimnasBatchMapNames[94] = {
    "A10.dat",
    "A10_b1.dat",
    "B2.dat",
    "B2_b1.dat",
    "D13.dat",
    "D13_b1.dat",
    "D4.dat",
    "D4_b1.dat",
    "D5.dat",
    "D5_b1.dat",
    "E13_b1.dat",
    "E13_b1_a.dat",
    "E13_b2.dat",
    "F13_b2.dat",
    "F13_b3.dat",
    "F14.dat",
    "G13_b2.dat",
    "G13_b3.dat",
    "G14.dat",
    "G16.dat",
    "G4_b3.dat",
    "H11_a.dat",
    "H16.dat",
    "H16_a.dat",
    "H3.dat",
    "H3_b1.dat",
    "H3_b2.dat",
    "H4_b2.dat",
    "H4_b2_a.dat",
    "H4_b3.dat",
    "H8.dat",
    "H8_b1.dat",
    "H8_b2.dat",
    "H8_b3.dat",
    "H9_b1.dat",
    "H9_b1_a.dat",
    "H9_b2.dat",
    "I13.dat",
    "I14_b1.dat",
    "I15.dat",
    "I16.dat",
    "I3_b1.dat",
    "I3_b2.dat",
    "I4_a.dat",
    "I8_b3.dat",
    "J13_b2.dat",
    "J13_b3.dat",
    "J14_b1.dat",
    "J14_b1_a.dat",
    "J14_b2.dat",
    "J15.dat",
    "J8_b3.dat",
    "J9.dat",
    "J9_b1.dat",
    "J9_b1_a.dat",
    "J9_b2.dat",
    "K13_b3.dat",
    "K15.dat",
    "L10.dat",
    "L11.dat",
    "L12.dat",
    "L13.dat",
    "L14.dat",
    "L15.dat",
    "M10.dat",
    "M13.dat",
    "M14.dat",
    "M2.dat",
    "M3.dat",
    "M4.dat",
    "M5.dat",
    "M6.dat",
    "M7.dat",
    "M8.dat",
    "M9.dat",
    "N10.dat",
    "N3.dat",
    "N4.dat",
    "N5.dat",
    "N6.dat",
    "N7.dat",
    "N8.dat",
    "N9.dat",
    "O3.dat",
    "O3_b1.dat",
    "O4.dat",
    "O8.dat",
    "O9.dat",
    "P1.dat",
    "P1_b1.dat",
    "P1_b2.dat",
    "P3.dat",
    "P3_b1.dat",
    "P3_m.dat",
};

#endif  // AIMNAS_DELTAS_H
