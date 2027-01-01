/* SPDX-License-Identifier: Apache-2.0 */
#include "msconnector/headers.h"
#include "msconnector/log_sanitize.h"
#include <ctype.h>
#include <stddef.h>
#include <string.h>

static int header_name_equal_n(const char *left, size_t left_size, const char *right) {
    if (left == 0 || right == 0 || strlen(right) != left_size) { return 0; }
    for (size_t index = 0; index < left_size; ++index) {
        if (tolower((unsigned char)left[index]) != tolower((unsigned char)right[index])) { return 0; }
    }
    return 1;
}
int msconnector_header_name_equals(const msconnector_header *header, const char *name) { return header != 0 && header_name_equal_n(header->name, header->name_size, name); }
const msconnector_header *msconnector_headers_find_first(const msconnector_header *headers, size_t header_count, const char *name) { return msconnector_headers_find(headers, header_count, name); }
const msconnector_header *msconnector_headers_find(const msconnector_header *headers, size_t header_count, const char *name) {
    if (headers == 0 || name == 0) { return 0; }
    for (size_t index = 0; index < header_count; ++index) { if (msconnector_header_name_equals(&headers[index], name)) { return &headers[index]; } }
    return 0;
}
int msconnector_headers_find_value_slice(const msconnector_header *headers, size_t header_count, const char *name, const char **value, size_t *value_size) {
    const msconnector_header *header = msconnector_headers_find(headers, header_count, name);
    if (value != 0) { *value = 0; }
    if (value_size != 0) { *value_size = 0; }
    if (header == 0 || header->value == 0) { return 0; }
    if (value != 0) { *value = header->value; }
    if (value_size != 0) { *value_size = header->value_size; }
    return 1;
}
