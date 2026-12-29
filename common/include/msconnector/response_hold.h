/* SPDX-License-Identifier: Apache-2.0 */
#ifndef MSCONNECTOR_RESPONSE_HOLD_H
#define MSCONNECTOR_RESPONSE_HOLD_H

#include <stddef.h>
#include "msconnector/options.h"
#include "msconnector/late_intervention.h"

/* Every connector keeps a response of up to this many body bytes back until
 * Phase 4 is decided, so that its mode can select the rule action. A larger
 * response is released and gets the late intervention of its phase4 mode. */
#define MSCONNECTOR_RESPONSE_HOLD_LIMIT 65536U

/* Only for a healthy ordinary P4 rule on a complete, held response. Native
 * errors and body-limit rejection retain their own enforcement paths. */
static inline msconnector_late_intervention_action
msconnector_response_hold_rule_action(enum msconnector_phase4_mode mode)
{
    if (mode == MSCONNECTOR_PHASE4_MODE_SAFE) {
        return MSCONNECTOR_LATE_INTERVENTION_LOG_ONLY;
    }
    if (mode == MSCONNECTOR_PHASE4_MODE_STRICT) {
        return MSCONNECTOR_LATE_INTERVENTION_ABORT_CONNECTION;
    }
    return MSCONNECTOR_LATE_INTERVENTION_DENY_IF_POSSIBLE;
}

/* Whether a media type is delivered piece by piece by intent. Such a response
 * can stay open without ever reaching the limit and must not be held. */
static inline int msconnector_response_hold_exempt_type(
    const char *type, size_t length)
{
    static const char *const prefixes[] = {
        "text/event-stream", "application/grpc", "multipart/x-mixed-replace"
    };

    for (size_t item = 0U; type != NULL &&
            item < sizeof(prefixes) / sizeof(prefixes[0]); ++item) {
        const char *prefix = prefixes[item];
        size_t index = 0U;

        while (index < length && prefix[index] != '\0') {
            const char byte = type[index] >= 'A' && type[index] <= 'Z' ?
                (char)(type[index] - 'A' + 'a') : type[index];

            if (byte != prefix[index]) {
                break;
            }
            ++index;
        }
        if (prefix[index] == '\0') {
            return 1;
        }
    }
    return 0;
}

#endif
