/* SPDX-License-Identifier: Apache-2.0 */
#include "msconnector/response_helpers.h"
#include "msconnector/headers.h"
#include "msconnector/http_status.h"
#include "msconnector/resource_limits.h"
#include "header_validation_internal.h"
#include <string.h>

void msconnector_response_init(msconnector_response *response) { if (response != 0) { memset(response, 0, sizeof(*response)); } }
int msconnector_response_validate(const msconnector_response *response) {
    if (response == 0) { return 0; }
    if (response->status != 0 && !msconnector_http_status_is_valid(response->status)) { return 0; }
    if (response->header_count > 0U && response->headers == 0) { return 0; }
    for (size_t i = 0; i < response->header_count; ++i) { if (!msconnector_header_is_valid(&response->headers[i])) { return 0; } }
    if (response->body.size > 0U && response->body.data == 0) { return 0; }
    return 1;
}
