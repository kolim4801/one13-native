/* JA2 Native Port fingerprints for reviewed original EDT mail. */
#ifndef JA2N_EMAIL_REPLY_SIGNATURE_H
#define JA2N_EMAIL_REPLY_SIGNATURE_H

#include <stddef.h>
#include <stdint.h>

enum { JA2_MAIL_EDT_RECORD_BYTES = 640 };
#define JA2_MAIL_SIGNATURE_START UINT64_C(14695981039346656037)

/* Hash the saved code units up to and including each terminator. The unused
   bytes in every fixed-size record vary with the original editor. */
static inline uint64_t ja2_mail_signature_record(uint64_t hash, const uint8_t bytes[JA2_MAIL_EDT_RECORD_BYTES])
{
    for (size_t i = 0; i < JA2_MAIL_EDT_RECORD_BYTES; i += 2) {
        hash = (hash ^ bytes[i]) * UINT64_C(1099511628211);
        hash = (hash ^ bytes[i + 1]) * UINT64_C(1099511628211);
        if (!bytes[i] && !bytes[i + 1]) return hash;
    }
    return 0;
}

#endif
