/* SPDX-License-Identifier: Apache-2.0 */
#include "msconnector/limits.h"
size_t msconnector_limit_header_count(void) { return MSCONNECTOR_MAX_HEADER_COUNT; }
size_t msconnector_limit_transaction_id_length(void) { return MSCONNECTOR_MAX_TRANSACTION_ID_LENGTH; }
size_t msconnector_limit_log_message_length(void) { return MSCONNECTOR_MAX_LOG_MESSAGE_LENGTH; }
