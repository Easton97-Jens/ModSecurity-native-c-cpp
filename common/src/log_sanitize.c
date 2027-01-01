/* SPDX-License-Identifier: Apache-2.0 */
#include "msconnector/log_sanitize.h"

size_t msconnector_sanitize_log_message(
    const char *src,
    size_t src_size,
    char *dst,
    size_t dst_size,
    int *truncated)
{
    return msconnector_log_copy_text(src, src_size, dst, dst_size, truncated);
}
