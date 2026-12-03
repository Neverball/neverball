#ifndef JOINSTR_H
#define JOINSTR_H 1

#include <string.h>
#include "common.h"
#include "strbuf.h"

static inline STRBUF joinstr_push(STRBUF sb, const char *tail)
{
    const size_t max_len = sizeof (sb.buf) - 1u;
    const size_t head_len = MIN(strlen(sb.buf), max_len);
    const size_t tail_len = tail ? MIN(strlen(tail), max_len - head_len) : 0u;

    if (tail_len > 0)
        memcpy(sb.buf + head_len, tail, tail_len);

    sb.buf[head_len + tail_len] = 0;

    return sb;
}

static inline STRBUF joinstr(const char *head, const char *tail)
{
    STRBUF sb = { "" };

    sb = joinstr_push(sb, head);
    sb = joinstr_push(sb, tail);

    return sb;
}

static inline STRBUF joinstr_3(const char *head, const char *middle, const char *tail)
{
    STRBUF sb = { "" };

    sb = joinstr_push(sb, head);
    sb = joinstr_push(sb, middle);
    sb = joinstr_push(sb, tail);

    return sb;
}

#endif