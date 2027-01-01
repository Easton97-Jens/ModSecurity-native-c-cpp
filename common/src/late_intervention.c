/* SPDX-License-Identifier: Apache-2.0 */
#include "msconnector/late_intervention.h"

static msconnector_late_intervention_action
msconnector_late_intervention_policy_action_sanitize(
    msconnector_late_intervention_action action) {
    switch (action) {
    case MSCONNECTOR_LATE_INTERVENTION_LOG_ONLY:
    case MSCONNECTOR_LATE_INTERVENTION_DENY_IF_POSSIBLE:
    case MSCONNECTOR_LATE_INTERVENTION_ABORT_CONNECTION:
        return action;
    case MSCONNECTOR_LATE_INTERVENTION_STREAM_RESET:
    default:
        /* A policy cannot request a stream reset. Only the connector knows
         * the transport and the stream it would reset. */
        return MSCONNECTOR_LATE_INTERVENTION_LOG_ONLY;
    }
}

void msconnector_late_intervention_policy_init(
    msconnector_late_intervention_policy *policy) {
    if (policy == 0) {
        return;
    }

    policy->default_action = MSCONNECTOR_LATE_INTERVENTION_LOG_ONLY;
    policy->strict_action = MSCONNECTOR_LATE_INTERVENTION_ABORT_CONNECTION;
}

const char *msconnector_late_intervention_action_name(
    msconnector_late_intervention_action action) {
    switch (action) {
    case MSCONNECTOR_LATE_INTERVENTION_LOG_ONLY:
        return "log_only";
    case MSCONNECTOR_LATE_INTERVENTION_DENY_IF_POSSIBLE:
        return "deny_if_possible";
    case MSCONNECTOR_LATE_INTERVENTION_ABORT_CONNECTION:
        return "abort_connection";
    case MSCONNECTOR_LATE_INTERVENTION_STREAM_RESET:
        return "stream_reset";
    default:
        return "unknown";
    }
}

msconnector_late_intervention_action msconnector_late_intervention_resolve(
    const msconnector_late_intervention_policy *policy,
    int response_headers_committed,
    int response_body_started,
    int strict_mode) {
    msconnector_late_intervention_policy fallback_policy;

    if (policy == 0) {
        msconnector_late_intervention_policy_init(&fallback_policy);
        policy = &fallback_policy;
    }

    if (response_headers_committed || response_body_started) {
        if (strict_mode) {
            return msconnector_late_intervention_policy_action_sanitize(
                policy->strict_action);
        }
        return msconnector_late_intervention_policy_action_sanitize(
            policy->default_action);
    }

    return MSCONNECTOR_LATE_INTERVENTION_DENY_IF_POSSIBLE;
}
