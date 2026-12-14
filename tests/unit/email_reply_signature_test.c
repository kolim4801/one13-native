#include "EmailReplySignature.h"

#include <assert.h>
#include <string.h>

int main(void)
{
    uint8_t subject[JA2_MAIL_EDT_RECORD_BYTES] = {'H', 0, 'i', 0, 0, 0};
    uint8_t body[JA2_MAIL_EDT_RECORD_BYTES] = {'A', 0, 0, 0};
    const uint64_t title = ja2_mail_signature_record(JA2_MAIL_SIGNATURE_START, subject);
    const uint64_t original = ja2_mail_signature_record(title, body);
    assert(title && original && title != original);

    /* Padding is not part of the message, but an altered body is. */
    body[4] = 0xff;
    assert(ja2_mail_signature_record(title, body) == original);
    body[0] = 'B';
    assert(ja2_mail_signature_record(title, body) != original);
    body[0] = 'A';
    body[1] = 1;
    assert(ja2_mail_signature_record(title, body) != original);

    memset(body, 0xff, sizeof body);
    assert(ja2_mail_signature_record(title, body) == 0);
    return 0;
}
