/* SPDX-License-Identifier: Apache-2.0 */
/*
 * Shared access to the log file table for native calls that can write a log.
 *
 * libModSecurity writes the debug log in every phase and looks the file up in
 * the table that a rules set merge changes. Each call below holds the shared
 * lock only while the library runs, never while Apache waits for a client.
 * Include this header after all others in a source file that calls the library.
 */
#ifndef MSC_NATIVE_LOG_H
#define MSC_NATIVE_LOG_H

#include <stddef.h>

#include "mod_security3.h"
#include "msc_config.h"

static inline Transaction *msc_locked_new_transaction(ModSecurity *engine,
    RulesSet *rules, void *log_data)
{
    Transaction *transaction;

    msc_log_files_read_lock();
    transaction = msc_new_transaction(engine, rules, log_data);
    msc_log_files_read_unlock();
    return transaction;
}

static inline Transaction *msc_locked_new_transaction_with_id(
    ModSecurity *engine, RulesSet *rules, const char *id, void *log_data)
{
    Transaction *transaction;

    msc_log_files_read_lock();
    transaction = msc_new_transaction_with_id(engine, rules, id, log_data);
    msc_log_files_read_unlock();
    return transaction;
}

static inline int msc_locked_process_connection(Transaction *transaction,
    const char *client, int client_port, const char *server, int server_port)
{
    int result;

    msc_log_files_read_lock();
    result = msc_process_connection(transaction, client, client_port, server,
        server_port);
    msc_log_files_read_unlock();
    return result;
}

static inline int msc_locked_process_uri(Transaction *transaction,
    const char *uri, const char *method, const char *http_version)
{
    int result;

    msc_log_files_read_lock();
    result = msc_process_uri(transaction, uri, method, http_version);
    msc_log_files_read_unlock();
    return result;
}

static inline int msc_locked_process_request_headers(Transaction *transaction)
{
    int result;

    msc_log_files_read_lock();
    result = msc_process_request_headers(transaction);
    msc_log_files_read_unlock();
    return result;
}

static inline int msc_locked_append_request_body(Transaction *transaction,
    const unsigned char *body, size_t size)
{
    int result;

    msc_log_files_read_lock();
    result = msc_append_request_body(transaction, body, size);
    msc_log_files_read_unlock();
    return result;
}

static inline int msc_locked_process_request_body(Transaction *transaction)
{
    int result;

    msc_log_files_read_lock();
    result = msc_process_request_body(transaction);
    msc_log_files_read_unlock();
    return result;
}

static inline int msc_locked_process_response_headers(Transaction *transaction,
    int code, const char *protocol)
{
    int result;

    msc_log_files_read_lock();
    result = msc_process_response_headers(transaction, code, protocol);
    msc_log_files_read_unlock();
    return result;
}

static inline int msc_locked_append_response_body(Transaction *transaction,
    const unsigned char *body, size_t size)
{
    int result;

    msc_log_files_read_lock();
    result = msc_append_response_body(transaction, body, size);
    msc_log_files_read_unlock();
    return result;
}

static inline int msc_locked_process_response_body(Transaction *transaction)
{
    int result;

    msc_log_files_read_lock();
    result = msc_process_response_body(transaction);
    msc_log_files_read_unlock();
    return result;
}

static inline int msc_locked_process_logging(Transaction *transaction)
{
    int result;

    msc_log_files_read_lock();
    result = msc_process_logging(transaction);
    msc_log_files_read_unlock();
    return result;
}

/* Route the plain names here, so that no call site can miss the lock. */
#define msc_new_transaction msc_locked_new_transaction
#define msc_new_transaction_with_id msc_locked_new_transaction_with_id
#define msc_process_connection msc_locked_process_connection
#define msc_process_uri msc_locked_process_uri
#define msc_process_request_headers msc_locked_process_request_headers
#define msc_append_request_body msc_locked_append_request_body
#define msc_process_request_body msc_locked_process_request_body
#define msc_process_response_headers msc_locked_process_response_headers
#define msc_append_response_body msc_locked_append_response_body
#define msc_process_response_body msc_locked_process_response_body
#define msc_process_logging msc_locked_process_logging

#endif /* MSC_NATIVE_LOG_H */
