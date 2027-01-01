/* SPDX-License-Identifier: Apache-2.0 */
#ifndef MSCONNECTOR_RESPONSE_HELPERS_H
#define MSCONNECTOR_RESPONSE_HELPERS_H
#include "msconnector/response.h"
#include "msconnector/resource_limits.h"
#ifdef __cplusplus
extern "C" {
#endif
void msconnector_response_init(msconnector_response *response);
int msconnector_response_validate(const msconnector_response *response);
#ifdef __cplusplus
}
#endif
#endif
