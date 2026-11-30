/* Reads the names of a list kept as one text and a table of ends. */

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "foundation/library.h"

/* Returns where the name at a position ends: ten decimal digits of the
 * table. A position before the first name ends at zero. */
static uint64_t texts_end(const fdn_string *ends, int32_t index) {
    const size_t place = (size_t)index * 10u;
    uint64_t value = 0;
    size_t digit;
    if (index < 0 || place + 10u > ends->length) {
        return 0;
    }
    for (digit = 0; digit < 10u; ++digit) {
        value = value * 10u + (uint64_t)(ends->data[place + digit] - '0');
    }
    return value;
}

/* Finds the bytes of the name at a position; false past the list. */
static int texts_span(const fdn_string *data, const fdn_string *ends,
                      int32_t count, int32_t index, size_t *start,
                      size_t *length) {
    uint64_t from;
    uint64_t to;
    if (index < 0 || index >= count) {
        return 0;
    }
    from = texts_end(ends, index - 1) + 1u;
    to = texts_end(ends, index);
    if (to < from || to > data->length) {
        return 0;
    }
    *start = (size_t)from;
    *length = (size_t)(to - from);
    return 1;
}

fdn_string texts_list_at(const fdn_string *data, const fdn_string *ends,
                         int32_t count, int32_t index) {
    fdn_string value;
    size_t start = 0;
    size_t length = 0;
    char *copy;
    if (!texts_span(data, ends, count, index, &start, &length) ||
        length == 0) {
        return fdn_string_static("", 0);
    }
    copy = fdn_alloc(length + 1);
    memcpy(copy, data->data + start, length);
    copy[length] = '\0';
    value.data = copy;
    value.length = length;
    value.owned = 1;
    return value;
}

uint32_t texts_list_is(const fdn_string *data, const fdn_string *ends,
                       int32_t count, int32_t index, const fdn_string *value) {
    size_t start = 0;
    size_t length = 0;
    if (!texts_span(data, ends, count, index, &start, &length)) {
        return 0u;
    }
    if (length != value->length) {
        return 0u;
    }
    return length == 0 || memcmp(data->data + start, value->data, length) == 0
               ? 1u
               : 0u;
}

uint64_t texts_list_end(const fdn_string *ends, int32_t index) {
    return texts_end(ends, index);
}
