#!/usr/bin/env python3
# SPDX-License-Identifier: Apache-2.0
"""Reject HAProxy sources whose overlay anchors would require an offset."""

from __future__ import annotations

import argparse
from pathlib import Path
import sys


ANCHOR_LINE = 999
EXPECTED_LINES = (
    "        src/hpack-huff.o src/hpack-enc.o src/ebtree.o src/hash.o\t\\",
    "        src/version.o src/ncbmbuf.o",
    "",
    "ifneq ($(TRACE),)",
    "  OBJS += src/calltrace.o",
    "endif",
)

HOST_ANCHORS = (
    (
        "include/haproxy/filters.h",
        104,
        (
            "void flt_stream_check_timeouts(struct stream *s);",
            "",
            "int  flt_http_payload(struct stream *s, struct http_msg *msg, unsigned int len);",
            "int  flt_http_end(struct stream *s, struct http_msg *msg);",
            "",
            "void flt_http_reset(struct stream *s, struct http_msg *msg);",
        ),
    ),
    (
        "src/http_ana.c",
        1062,
        (
            " missing_data_or_waiting:",
            "\t/* stop waiting for data if the input is closed before the end */",
            "\tif (msg->msg_state < HTTP_MSG_ENDING && (s->scf->flags & (SC_FL_ABRT_DONE|SC_FL_EOS)))",
            "\t\tgoto return_cli_abort;",
            "",
            " waiting:",
            "\t/* waiting for the last bits to leave the buffer */",
            "\tif (s->scb->flags & SC_FL_SHUT_DONE) {",
        ),
    ),
)


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--makefile", type=Path, required=True)
    args = parser.parse_args()

    try:
        lines = args.makefile.read_text(encoding="utf-8").splitlines()
    except OSError as exc:
        print(f"cannot read HAProxy Makefile: {exc}", file=sys.stderr)
        return 1

    actual = tuple(lines[ANCHOR_LINE - 1 : ANCHOR_LINE - 1 + len(EXPECTED_LINES)])
    if actual != EXPECTED_LINES:
        print(
            "HAProxy Makefile does not match the overlay anchor for the release "
            "in version-contract.json; "
            "refusing offset or fuzzy patch application",
            file=sys.stderr,
        )
        return 1
    for relative, line, expected in HOST_ANCHORS:
        try:
            host_lines = (args.makefile.parent / relative).read_text(encoding="utf-8").splitlines()
        except OSError as exc:
            print(f"cannot read HAProxy replay anchor {relative}: {exc}", file=sys.stderr)
            return 1
        if tuple(host_lines[line - 1 : line - 1 + len(expected)]) != expected:
            print(
                f"HAProxy {relative} does not match the pinned replay anchor; "
                "refusing offset or fuzzy patch application",
                file=sys.stderr,
            )
            return 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
