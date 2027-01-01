/* SPDX-License-Identifier: Apache-2.0 */
#include "msconnector/status.h"

const char *msconnector_status_name(enum msconnector_status status) {
    switch (status) {
    case MSCONNECTOR_STATUS_OK:
        return "ok";
    case MSCONNECTOR_STATUS_ERROR:
        return "error";
    case MSCONNECTOR_STATUS_BLOCKED:
        return "blocked";
    case MSCONNECTOR_STATUS_UNSUPPORTED:
        return "unsupported";
    default:
        return "error";
    }
}
