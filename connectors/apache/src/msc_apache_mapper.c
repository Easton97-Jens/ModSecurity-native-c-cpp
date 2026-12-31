/* SPDX-License-Identifier: Apache-2.0 */
#include "msc_apache_mapper.h"

#include <apr_strings.h>
#include <string.h>

const char *msc_apache_request_target(request_rec *r)
{
    const char *target = r->unparsed_uri;
    const char *authority;

    if (target == NULL || target[0] == '\0')
    {
        return "/";
    }
    if (target[0] == '/' || r->parsed_uri.scheme == NULL)
    {
        return target;
    }
    /* r->parsed_uri.path is already decoded at this point. Cut the original
     * text instead, so that the engine does not decode it a second time. */
    authority = strstr(target, "://");
    if (authority == NULL)
    {
        return target;
    }
    target = authority + 3 + strcspn(authority + 3, "/?#");
    /* "http://host?query" has an empty path, which stands for "/". */
    return target[0] == '/' ? target : apr_pstrcat(r->pool, "/", target, NULL);
}

const char *msc_apache_local_address(const request_rec *r)
{
    if (r->connection != NULL && r->connection->local_ip != NULL)
    {
        return r->connection->local_ip;
    }
    return r->server != NULL ? r->server->server_hostname : NULL;
}

int msc_apache_local_port(const request_rec *r)
{
    if (r->connection != NULL && r->connection->local_addr != NULL)
    {
        return r->connection->local_addr->port;
    }
    return r->server != NULL ? (int)r->server->port : 0;
}
