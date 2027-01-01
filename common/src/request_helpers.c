/* SPDX-License-Identifier: Apache-2.0 */
#include "msconnector/request_helpers.h"
#include "msconnector/headers.h"
#include "msconnector/resource_limits.h"
#include "header_validation_internal.h"
#include <string.h>

static int nonempty(const char *value) { return value != 0 && value[0] != '\0'; }
void msconnector_request_init(msconnector_request *request) { if (request != 0) { memset(request, 0, sizeof(*request)); } }
int msconnector_request_validate(const msconnector_request *request) {
    if (request == 0 || !nonempty(request->method) || !nonempty(request->uri)) { return 0; }
    if (request->header_count > 0U && request->headers == 0) { return 0; }
    for (size_t i = 0; i < request->header_count; ++i) { if (!msconnector_header_is_valid(&request->headers[i])) { return 0; } }
    if (request->body.size > 0U && request->body.data == 0) { return 0; }
    return 1;
}
