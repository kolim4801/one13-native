#ifndef JA2C_IOV_H
#define JA2C_IOV_H
#include <stdbool.h>
#define JA2C_IOV_REVISION "iov-c11-v1"
/* Fresh outputs inside the caller's private staging directory. Discard both on failure. */
bool ja2c_iov_merge(const char *stock, const char *iov, const char *base, const char *catalog,
                    const char *pool, const char *drops);
#endif
