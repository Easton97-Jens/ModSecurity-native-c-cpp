/* SPDX-License-Identifier: Apache-2.0 */
#ifndef MSCONNECTOR_REQUEST_HELPERS_H
#define MSCONNECTOR_REQUEST_HELPERS_H
#include "msconnector/request.h"
#include "msconnector/resource_limits.h"
#ifdef __cplusplus
extern "C" {
#endif
void msconnector_request_init(msconnector_request *request);
int msconnector_request_validate(const msconnector_request *request);
#ifdef __cplusplus
}
#endif
#endif
