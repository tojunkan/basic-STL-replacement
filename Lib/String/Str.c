#include "Str.h"
#include <assert.h>
#include <ctype.h>

/* ========================================================================
   Dynamic String Implementation

   Growth strategy:
     - Capacity doubles when below 1 MiB
     - Capacity grows by 1 MiB when above 1 MiB
     - Minimum capacity after creation: 16 bytes
     - Capacity always includes room for the null terminator

   Mutation functions (strAppend, strInsert, etc.) return the new pointer
   because realloc may move the buffer. Caller MUST reassign:
       s = string_append(s, "suffix");
   ======================================================================== */

#define STR_MIN_CAP   16
#define STR_GROW_LIMIT (1024 * 1024)  /* 1 MiB */

/* ========================================================================
   Internal Helpers
   ======================================================================== */

static int growCapacity(int current, int needed) {
    int cap = (current > 0) ? current : STR_MIN_CAP;
    while (cap < needed) {
        if (cap < STR_GROW_LIMIT)
            cap *= 2;
        else
            cap += STR_GROW_LIMIT;
    }
    return cap;
}

/** Ensure capacity >= needed bytes (including \0). Returns 1 on success. */
static int ensureCap(String *s, int needed) {
    if (s->capacity >= needed) return 1;
    int newCap = growCapacity(s->capacity, needed);
    char *newBuf = (char*)realloc(s->buf, (size_t)newCap);
    if (!newBuf) {
        fprintf(stderr, "Error: String: realloc failed for %d bytes\n", newCap);
        return 0;
    }
    s->buf = newBuf;
    s->capacity = newCap;
    return 1;
}

/* ========================================================================
   Lifecycle
   ======================================================================== */

String* string_create(const char *init) {
    String *s = (String*)malloc(sizeof(String));
    if (!s) {
        fprintf(stderr, "Error: strCreate: malloc failed for String\n");
        return NULL;
    }
    if (!init) init = "";
    int len = (int)strlen(init);
    int cap = growCapacity(0, len + 1);
    s->buf = (char*)malloc((size_t)cap);
    if (!s->buf) {
        fprintf(stderr, "Error: strCreate: malloc failed for buf\n");
        free(s);
        return NULL;
    }
    memcpy(s->buf, init, (size_t)len + 1);
    s->length   = len;
    s->capacity = cap;
    return s;
}

String* string_create_n(const char *init, int n) {
    String *s = (String*)malloc(sizeof(String));
    if (!s) {
        fprintf(stderr, "Error: strCreateN: malloc failed for String\n");
        return NULL;
    }
    if (!init || n <= 0) { init = ""; n = 0; }
    int cap = growCapacity(0, n + 1);
    s->buf = (char*)malloc((size_t)cap);
    if (!s->buf) {
        fprintf(stderr, "Error: strCreateN: malloc failed for buf\n");
        free(s);
        return NULL;
    }
    memcpy(s->buf, init, (size_t)n);
    s->buf[n] = '\0';
    s->length   = n;
    s->capacity = cap;
    return s;
}

void string_destroy(String *s) {
    if (!s) return;
    free(s->buf);
    free(s);
}

String* string_copy(const String *s) {
    assert(s != NULL);
    return string_create_n(s->buf, s->length);
}

String* string_reserve(String *s, int minCap) {
    assert(s != NULL);
    if (!ensureCap(s, minCap)) return NULL;
    return s;
}

void string_clear(String *s) {
    if (!s) return;
    s->buf[0] = '\0';
    s->length = 0;
}

/* ========================================================================
   Query
   ======================================================================== */

int  string_length(const String *s)   { return s ? s->length   : 0; }
int  string_capacity(const String *s) { return s ? s->capacity : 0; }
int  string_empty(const String *s)  { return s ? (s->length == 0) : 1; }

const char* string_c_str(const String *s) { return s ? s->buf : ""; }

char string_at(const String *s, int index) {
    assert(s != NULL);
    if (index < 0 || index >= s->length) return '\0';
    return s->buf[index];
}

/* ========================================================================
   Modification — Append
   ======================================================================== */

String* string_append(String *s, const char *suffix) {
    assert(s != NULL);
    if (!suffix) return s;
    int slen = (int)strlen(suffix);
    if (slen == 0) return s;
    if (!ensureCap(s, s->length + slen + 1)) return s;
    memcpy(s->buf + s->length, suffix, (size_t)slen + 1);
    s->length += slen;
    return s;
}

String* string_append_str(String *s, const String *suffix) {
    assert(s != NULL);
    if (!suffix) return s;
    if (!ensureCap(s, s->length + suffix->length + 1)) return s;
    memcpy(s->buf + s->length, suffix->buf, (size_t)suffix->length + 1);
    s->length += suffix->length;
    return s;
}

String* string_push_back(String *s, char c) {
    assert(s != NULL);
    if (!ensureCap(s, s->length + 2)) return s;
    s->buf[s->length++] = c;
    s->buf[s->length] = '\0';
    return s;
}

/* ========================================================================
   Modification — Insert / Erase
   ======================================================================== */

String* string_insert(String *s, int pos, const char *sub) {
    assert(s != NULL);
    if (!sub) return s;
    if (pos < 0) pos = 0;
    if (pos > s->length) pos = s->length;
    int slen = (int)strlen(sub);
    if (slen == 0) return s;
    if (!ensureCap(s, s->length + slen + 1)) return s;
    memmove(s->buf + pos + slen, s->buf + pos,
            (size_t)(s->length - pos + 1));
    memcpy(s->buf + pos, sub, (size_t)slen);
    s->length += slen;
    return s;
}

String* string_erase(String *s, int pos, int len) {
    assert(s != NULL);
    if (pos < 0) { len += pos; pos = 0; }
    if (pos >= s->length || len <= 0) return s;
    if (pos + len > s->length) len = s->length - pos;
    memmove(s->buf + pos, s->buf + pos + len,
            (size_t)(s->length - pos - len + 1));
    s->length -= len;
    return s;
}

/* ========================================================================
   Modification — Replace (all occurrences)
   ======================================================================== */

String* string_replace(String *s, const char *oldStr, const char *newStr) {
    assert(s != NULL);
    if (!oldStr || !newStr) return s;
    int oldLen = (int)strlen(oldStr);
    if (oldLen == 0) return s;
    int newLen = (int)strlen(newStr);

    /* Count occurrences */
    int count = 0;
    const char *cur = s->buf;
    while ((cur = strstr(cur, oldStr))) { count++; cur += oldLen; }
    if (count == 0) return s;

    /* Build result in a temp buffer, then copy back */
    int resultLen = s->length + count * (newLen - oldLen);
    char *tmp = (char*)malloc((size_t)(resultLen + 1));
    if (!tmp) {
        fprintf(stderr, "Error: strReplace: malloc failed for tmp\n");
        return s;
    }
    char *dst = tmp;
    const char *src = s->buf;
    const char *found;
    while ((found = strstr(src, oldStr))) {
        int prefixLen = (int)(found - src);
        memcpy(dst, src, (size_t)prefixLen); dst += prefixLen;
        memcpy(dst, newStr, (size_t)newLen); dst += newLen;
        src = found + oldLen;
    }
    strcpy(dst, src);  /* Copy tail including \0 */

    if (!ensureCap(s, resultLen + 1)) { free(tmp); return s; }
    memcpy(s->buf, tmp, (size_t)(resultLen + 1));
    s->length = resultLen;
    free(tmp);
    return s;
}

/* ========================================================================
   Modification — Trim / Case / Reverse
   ======================================================================== */

String* string_trim_left(String *s) {
    assert(s != NULL);
    int i = 0;
    while (i < s->length && isspace((unsigned char)s->buf[i])) i++;
    if (i > 0) {
        memmove(s->buf, s->buf + i, (size_t)(s->length - i + 1));
        s->length -= i;
    }
    return s;
}

String* string_trim_right(String *s) {
    assert(s != NULL);
    int i = s->length - 1;
    while (i >= 0 && isspace((unsigned char)s->buf[i])) i--;
    s->length = i + 1;
    s->buf[s->length] = '\0';
    return s;
}

String* string_trim(String *s) {
    string_trim_right(s);
    return string_trim_left(s);
}

String* string_to_upper(String *s) {
    assert(s != NULL);
    for (int i = 0; i < s->length; i++)
        s->buf[i] = (char)toupper((unsigned char)s->buf[i]);
    return s;
}

String* string_to_lower(String *s) {
    assert(s != NULL);
    for (int i = 0; i < s->length; i++)
        s->buf[i] = (char)tolower((unsigned char)s->buf[i]);
    return s;
}

String* string_reverse(String *s) {
    assert(s != NULL);
    for (int i = 0, j = s->length - 1; i < j; i++, j--) {
        char t = s->buf[i];
        s->buf[i] = s->buf[j];
        s->buf[j] = t;
    }
    return s;
}

/* ========================================================================
   Search & Compare
   ======================================================================== */

int string_find(const String *s, const char *sub) {
    assert(s != NULL);
    if (!sub || !*sub) return 0;
    const char *found = strstr(s->buf, sub);
    return found ? (int)(found - s->buf) : -1;
}

int string_rfind(const String *s, const char *sub) {
    assert(s != NULL);
    if (!sub || !*sub) return s->length;
    int subLen = (int)strlen(sub);
    if (subLen > s->length) return -1;
    for (int i = s->length - subLen; i >= 0; i--) {
        if (strncmp(s->buf + i, sub, (size_t)subLen) == 0) return i;
    }
    return -1;
}

int string_count(const String *s, const char *sub) {
    assert(s != NULL);
    if (!sub || !*sub) return 0;
    int count = 0, subLen = (int)strlen(sub);
    const char *cur = s->buf;
    while ((cur = strstr(cur, sub))) { count++; cur += subLen; }
    return count;
}

int string_starts_with(const String *s, const char *prefix) {
    assert(s != NULL);
    if (!prefix) return 0;
    int plen = (int)strlen(prefix);
    if (plen > s->length) return 0;
    return strncmp(s->buf, prefix, (size_t)plen) == 0;
}

int string_ends_with(const String *s, const char *suffix) {
    assert(s != NULL);
    if (!suffix) return 0;
    int slen = (int)strlen(suffix);
    if (slen > s->length) return 0;
    return strcmp(s->buf + s->length - slen, suffix) == 0;
}

int string_compare(const String *a, const String *b) {
    assert(a != NULL && b != NULL);
    return strcmp(a->buf, b->buf);
}

int string_compare_cstr(const String *a, const char *b) {
    assert(a != NULL);
    if (!b) return 1;
    return strcmp(a->buf, b);
}

/* ========================================================================
   Conversion & Split/Join
   ======================================================================== */

String* string_from_int(int n) {
    char tmp[32];
    int written = snprintf(tmp, sizeof(tmp), "%d", n);
    return string_create_n(tmp, written);
}

int string_to_int(const String *s, int *out) {
    assert(s != NULL && out != NULL);
    char *end;
    long val = strtol(s->buf, &end, 10);
    if (end == s->buf || *end != '\0') return 0;  /* Not a pure integer */
    *out = (int)val;
    return 1;
}

char** string_split(const String *s, const char *delim, int *count) {
    assert(s != NULL && delim != NULL);

    /* First pass: count parts */
    int cap = 8, n = 0;
    char **parts = (char**)malloc((size_t)cap * sizeof(char*));
    if (!parts) {
        fprintf(stderr, "Error: strSplit: malloc failed for parts array\n");
        if (count) *count = 0;
        return NULL;
    }

    /* Make a temporary writable copy of buf (strtok modifies it) */
    char *tmp = (char*)malloc((size_t)(s->length + 1));
    if (!tmp) {
        fprintf(stderr, "Error: strSplit: malloc failed for tmp\n");
        free(parts);
        if (count) *count = 0;
        return NULL;
    }
    strcpy(tmp, s->buf);

    char *token = strtok(tmp, delim);
    while (token) {
        if (n >= cap) {
            cap *= 2;
            char **newParts = (char**)realloc(parts, (size_t)cap * sizeof(char*));
            if (!newParts) { free(parts); free(tmp); if (count) *count = 0; return NULL; }
            parts = newParts;
        }
        parts[n] = (char*)malloc(strlen(token) + 1);
        if (!parts[n]) {
            for (int i = 0; i < n; i++) free(parts[i]);
            free(parts); free(tmp);
            if (count) *count = 0;
            return NULL;
        }
        strcpy(parts[n], token);
        n++;
        token = strtok(NULL, delim);
    }
    free(tmp);
    if (count) *count = n;
    return parts;
}

String* string_join(char **parts, int n, const char *sep) {
    assert(parts != NULL);
    if (n <= 0) return string_create(NULL);

    int sepLen = sep ? (int)strlen(sep) : 0;
    /* Compute total length */
    int totalLen = 0;
    for (int i = 0; i < n; i++) {
        if (parts[i]) totalLen += (int)strlen(parts[i]);
    }
    totalLen += sepLen * (n > 0 ? n - 1 : 0);

    String *s = (String*)malloc(sizeof(String));
    if (!s) {
        fprintf(stderr, "Error: strJoin: malloc failed for String\n");
        return NULL;
    }
    int cap = growCapacity(0, totalLen + 1);
    s->buf = (char*)malloc((size_t)cap);
    if (!s->buf) {
        fprintf(stderr, "Error: strJoin: malloc failed for buf\n");
        free(s);
        return NULL;
    }

    char *dst = s->buf;
    for (int i = 0; i < n; i++) {
        if (i > 0 && sepLen > 0) {
            memcpy(dst, sep, (size_t)sepLen);
            dst += sepLen;
        }
        if (parts[i]) {
            int plen = (int)strlen(parts[i]);
            memcpy(dst, parts[i], (size_t)plen);
            dst += plen;
        }
    }
    *dst = '\0';
    s->length   = totalLen;
    s->capacity = cap;
    return s;
}
