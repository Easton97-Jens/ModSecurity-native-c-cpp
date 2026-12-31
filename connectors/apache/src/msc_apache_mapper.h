/* SPDX-License-Identifier: Apache-2.0 */
#ifndef MSC_APACHE_MAPPER_H
#define MSC_APACHE_MAPPER_H

#include "httpd.h"

/* The request target that rules see: the path and the query, also when the
 * client sent the absolute form "http://host/path". */
const char *msc_apache_request_target(request_rec *r);

/* Address and port at which Apache accepted the connection. */
const char *msc_apache_local_address(const request_rec *r);
int msc_apache_local_port(const request_rec *r);

#endif
