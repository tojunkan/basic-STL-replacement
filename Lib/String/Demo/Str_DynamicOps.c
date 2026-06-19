/*
 * Str_DynamicOps.c — Dynamic String Operations Demo
 *
 * Demonstrates the full API of the String struct:
 *   - Create, dup, reserve, clear, destroy
 *   - Append / insert / erase / replace
 *   - Trim / case / reverse
 *   - Find / startsWith / endsWith / count / compare
 *   - Split / join / fromInt / toInt
 */

#include "../Str.h"

static void section(const char *title) {
    printf("\n----- %s -----\n\n", title);
}

int main(void) {
    /* ======== Lifecycle ======== */
    section("1. Create & Query");

    String *s = string_create("Hello World");
    printf("Created: \"%s\"\n", string_c_str(s));
    printf("  length=%d, capacity=%d, isEmpty=%d\n",
           string_length(s), string_capacity(s), string_empty(s));
    printf("  charAt(0)='%c', charAt(6)='%c', charAt(99)='%c' (out of bounds)\n",
           string_at(s, 0), string_at(s, 6), string_at(s, 99));

    /* ======== Append & Insert & Erase ======== */
    section("2. Append / Insert / Erase");

    s = string_append(s, " from C");
    printf("After append: \"%s\"\n", string_c_str(s));

    s = string_push_back(s, '!');
    printf("After appendChar: \"%s\"\n", string_c_str(s));

    s = string_insert(s, 6, "Beautiful ");
    printf("After insert at 6: \"%s\"\n", string_c_str(s));

    s = string_erase(s, 6, 10);  /* Remove "Beautiful " */
    printf("After erase(6,10): \"%s\"\n", string_c_str(s));

    /* ======== Replace ======== */
    section("3. Replace");

    s = string_replace(s, "World", "Universe");
    printf("Replace 'World' → 'Universe': \"%s\"\n", string_c_str(s));

    s = string_replace(s, "l", "LL");
    printf("Replace 'l' → 'LL': \"%s\"\n", string_c_str(s));

    /* ======== Trim & Case & Reverse ======== */
    section("4. Trim / Case / Reverse");

    String *t = string_create("  \t  Trim Me  \n  ");
    printf("Original:  \"%s\"\n", string_c_str(t));
    t = string_trim(t);
    printf("After trim: \"%s\"\n", string_c_str(t));
    string_destroy(t);

    s = string_to_upper(s);
    printf("To upper: \"%s\"\n", string_c_str(s));
    s = string_to_lower(s);
    printf("To lower: \"%s\"\n", string_c_str(s));

    String *r = string_create("radar");
    printf("Before reverse: \"%s\"\n", string_c_str(r));
    r = string_reverse(r);
    printf("After reverse:  \"%s\" (same = palindrome!)\n", string_c_str(r));
    string_destroy(r);

    /* ======== Search & Compare ======== */
    section("5. Find / StartsWith / Count / Compare");

    String *text = string_create("the cat and the hat sat on the mat");
    printf("Text: \"%s\"\n", string_c_str(text));
    printf("  find(\"the\"):     %d\n", string_find(text, "the"));
    printf("  rfind(\"the\"):    %d\n", string_rfind(text, "the"));
    printf("  count(\"the\"):    %d\n", string_count(text, "the"));
    printf("  startsWith(\"the\"): %d\n", string_starts_with(text, "the"));
    printf("  endsWith(\"mat\"):   %d\n", string_ends_with(text, "mat"));

    String *dup = string_copy(text);
    printf("  compare with dup: %d (0 = equal)\n", string_compare(text, dup));
    string_destroy(dup); string_destroy(text);

    /* ======== Split & Join ======== */
    section("6. Split & Join");

    String *csv = string_create("apple,banana,cherry,date");
    printf("CSV: \"%s\"\n", string_c_str(csv));

    int count = 0;
    char **parts = string_split(csv, ",", &count);
    printf("Split into %d parts:\n", count);
    for (int i = 0; i < count; i++)
        printf("  [%d] \"%s\"\n", i, parts[i]);

    String *joined = string_join(parts, count, " | ");
    printf("Joined with \" | \": \"%s\"\n", string_c_str(joined));

    for (int i = 0; i < count; i++) free(parts[i]);
    free(parts);
    string_destroy(joined); string_destroy(csv);

    /* ======== Integer Conversion ======== */
    section("7. Integer Conversion");

    String *num = string_from_int(-12345);
    printf("string_from_int(-12345): \"%s\"\n", string_c_str(num));

    int val;
    if (string_to_int(num, &val))
        printf("strToInt → %d\n", val);
    string_destroy(num);

    string_destroy(s);
    printf("\n=== All String operations demonstrated. ===\n");
    return 0;
}
