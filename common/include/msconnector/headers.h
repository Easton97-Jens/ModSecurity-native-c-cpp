/* SPDX-License-Identifier: Apache-2.0 */
#ifndef MSCONNECTOR_HEADERS_H
#define MSCONNECTOR_HEADERS_H

#include "msconnector/request.h"

#include <string.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Headers are used by length and as C strings. An embedded NUL would make the
 * inspected text differ from the text the host forwards, so host boundaries
 * reject it. */
static inline int msconnector_headers_are_nul_free(const msconnector_header *headers, size_t header_count) {
    for (size_t index = 0U; headers != 0 && index < header_count; ++index) {
        const msconnector_header *header = &headers[index];
        if ((header->name != 0 && header->name_size > 0U &&
                memchr(header->name, '\0', header->name_size) != 0) ||
            (header->value != 0 && header->value_size > 0U &&
                memchr(header->value, '\0', header->value_size) != 0)) {
            return 0;
        }
    }
    return 1;
}

/* Connector-neutral header helpers. They do not allocate and never modify caller-owned headers. */
int msconnector_header_name_equals(const msconnector_header *header, const char *name);
const msconnector_header *msconnector_headers_find(const msconnector_header *headers, size_t header_count, const char *name);
const msconnector_header *msconnector_headers_find_first(const msconnector_header *headers, size_t header_count, const char *name);
int msconnector_headers_find_value_slice(const msconnector_header *headers, size_t header_count, const char *name, const char **value, size_t *value_size);

#ifdef __cplusplus
}
#endif

#endif
