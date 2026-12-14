/* Arrangements without repetition: ranking and unranking.
 *
 * Given an alphabet of n distinct characters, an arrangement A(n,k) is a word
 * of length k whose characters are all different and taken from the alphabet.
 * Arrangements are ordered lexicographically; the order of characters is the
 * order in which they were typed in the alphabet.
 *
 * Part 1: word   -> its number
 * Part 2: number -> the word (for a given length k)
 *
 * Numbering starts at FIRST_NUMBER (1 by default; set to 0 for 0-based).
 *
 * Build: gcc -Wall -Wextra -o arrangements arrangements.c */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <ctype.h>

#define FIRST_NUMBER 1ULL
#define MAX_ALPHABET 20          /* 20!/0! ~ 2.4e18 fits into unsigned long long */
#define BUF_SIZE 256

typedef unsigned long long u64;

static char alphabet[MAX_ALPHABET + 1];
static int n = 0;

/* input */

/* Reads a line without the trailing newline.
 * Returns 0 on EOF, -1 if the line was too long, 1 on success. */
static int read_line(char *buf, size_t size)
{
    if (!fgets(buf, (int)size, stdin))
        return 0;
    size_t len = strlen(buf);
    if (len > 0 && buf[len - 1] == '\n') {
        buf[len - 1] = '\0';
        if (len > 1 && buf[len - 2] == '\r') buf[len - 2] = '\0';
        return 1;
    }
    /* no '\n': the line is too long (or the file ended) - discard the rest */
    int c, too_long = 0;
    while ((c = getchar()) != '\n' && c != EOF) too_long = 1;
    return too_long ? -1 : 1;
}

/* combinatorics */

/* A(m, t) = m * (m-1) * ... * (m-t+1); A(m, 0) = 1 */
static u64 arr_count(int m, int t)
{
    u64 r = 1;
    for (int i = 0; i < t; i++) r *= (u64)(m - i);
    return r;
}

/* alphabet */

static int validate_alphabet(const char *s)
{
    size_t len = strlen(s);
    if (len == 0) {
        printf("Error: the alphabet is empty. Enter at least one character.\n");
        return 0;
    }
    if (len > MAX_ALPHABET) {
        printf("Error: the alphabet has %zu characters, the maximum is %d "
               "(a larger alphabet could overflow the 64-bit arrangement count).\n",
               len, MAX_ALPHABET);
        return 0;
    }
    for (size_t i = 0; i < len; i++) {
        unsigned char c = (unsigned char)s[i];
        if (c >= 128) {
            printf("Error: the character at position %zu is not an ASCII character "
                   "(only ASCII is supported).\n", i + 1);
            return 0;
        }
        if (!isgraph(c)) {
            printf("Error: the character at position %zu is a space or a control "
                   "character; only visible characters are allowed.\n", i + 1);
            return 0;
        }
    }
    for (size_t i = 0; i < len; i++)
        for (size_t j = i + 1; j < len; j++)
            if (s[i] == s[j]) {
                printf("Error: the character '%c' is repeated in the alphabet "
                       "(positions %zu and %zu). All characters must be distinct.\n",
                       s[i], i + 1, j + 1);
                return 0;
            }
    return 1;
}

static void input_alphabet(void)
{
    char buf[BUF_SIZE];
    for (;;) {
        printf("Enter the alphabet (distinct visible ASCII characters without spaces, "
               "up to %d): ", MAX_ALPHABET);
        int r = read_line(buf, sizeof buf);
        if (r == 0) { printf("\nEnd of input.\n"); exit(0); }
        if (r < 0) {
            printf("Error: the input line is too long (maximum %d characters).\n", BUF_SIZE - 2);
            continue;
        }
        if (validate_alphabet(buf)) {
            strcpy(alphabet, buf);
            n = (int)strlen(buf);
            printf("Alphabet: \"%s\" (n = %d)\n", alphabet, n);
            return;
        }
    }
}

/* part 1: word -> number */

static void word_to_number(void)
{
    char buf[BUF_SIZE];
    printf("Enter an arrangement (a word): ");
    int r = read_line(buf, sizeof buf);
    if (r == 0) { printf("\nEnd of input.\n"); exit(0); }
    if (r < 0) { printf("Error: the input line is too long.\n"); return; }

    int k = (int)strlen(buf);
    if (k == 0) { printf("Error: the word is empty.\n"); return; }
    if (k > n) {
        printf("Error: the word length (%d) is greater than the alphabet size (%d); "
               "an arrangement without repetition of this length does not exist.\n", k, n);
        return;
    }

    int used[MAX_ALPHABET] = {0};
    int idx_in_alpha[BUF_SIZE];
    for (int i = 0; i < k; i++) {
        const char *p = memchr(alphabet, buf[i], (size_t)n);
        if (!p) {
            if (isgraph((unsigned char)buf[i]))
                printf("Error: the character '%c' at position %d is not in the alphabet \"%s\".\n",
                       buf[i], i + 1, alphabet);
            else
                printf("Error: invalid character at position %d "
                       "(space, control or non-ASCII character).\n", i + 1);
            return;
        }
        int a = (int)(p - alphabet);
        if (used[a]) {
            int first = 0;
            while (buf[first] != buf[i]) first++;
            printf("Error: the character '%c' is repeated (positions %d and %d). "
                   "All characters of an arrangement must be distinct.\n",
                   buf[i], first + 1, i + 1);
            return;
        }
        used[a] = 1;
        idx_in_alpha[i] = a;
    }

    int taken[MAX_ALPHABET] = {0};
    u64 rank = 0;
    for (int i = 0; i < k; i++) {
        int a = idx_in_alpha[i];
        int smaller_free = 0;
        for (int j = 0; j < a; j++)
            if (!taken[j]) smaller_free++;
        rank += (u64)smaller_free * arr_count(n - i - 1, k - i - 1);
        taken[a] = 1;
    }
    printf("Number of arrangement \"%s\": %llu  (total A(%d,%d) = %llu)\n",
           buf, rank + FIRST_NUMBER, n, k, arr_count(n, k));
}

/* part 2: number -> word */

static int read_u64_in_range(const char *prompt, u64 lo, u64 hi, u64 *out)
{
    char buf[BUF_SIZE];
    printf("%s", prompt);
    int r = read_line(buf, sizeof buf);
    if (r == 0) { printf("\nEnd of input.\n"); exit(0); }
    if (r < 0) { printf("Error: the input line is too long.\n"); return 0; }

    char *s = buf;
    while (*s == ' ' || *s == '\t') s++;
    size_t len = strlen(s);
    while (len > 0 && (s[len - 1] == ' ' || s[len - 1] == '\t')) s[--len] = '\0';

    if (len == 0) { printf("Error: nothing was entered, an integer is expected.\n"); return 0; }
    if (s[0] == '-') { printf("Error: the number must not be negative (got \"%s\").\n", s); return 0; }
    for (size_t i = 0; i < len; i++)
        if (!isdigit((unsigned char)s[i])) {
            printf("Error: \"%s\" is not a non-negative integer "
                   "(invalid character at position %zu).\n", s, i + 1);
            return 0;
        }
    errno = 0;
    u64 v = strtoull(s, NULL, 10);
    if (errno == ERANGE) {
        printf("Error: the number \"%s\" is too large.\n", s);
        return 0;
    }
    if (v < lo || v > hi) {
        printf("Error: the number %llu is out of the allowed range [%llu; %llu].\n", v, lo, hi);
        return 0;
    }
    *out = v;
    return 1;
}

static void number_to_word(void)
{
    u64 kk;
    char prompt[BUF_SIZE];
    snprintf(prompt, sizeof prompt, "Enter the arrangement length k (from 1 to %d): ", n);
    if (!read_u64_in_range(prompt, 1, (u64)n, &kk)) return;
    int k = (int)kk;

    u64 total = arr_count(n, k);
    u64 num;
    snprintf(prompt, sizeof prompt, "Enter the arrangement number (from %llu to %llu): ",
             FIRST_NUMBER, total - 1 + FIRST_NUMBER);
    if (!read_u64_in_range(prompt, FIRST_NUMBER, total - 1 + FIRST_NUMBER, &num)) return;

    u64 m = num - FIRST_NUMBER;
    int taken[MAX_ALPHABET] = {0};
    char word[MAX_ALPHABET + 1];
    for (int i = 0; i < k; i++) {
        u64 block = arr_count(n - i - 1, k - i - 1);
        int idx = (int)(m / block);
        m %= block;
        for (int j = 0; j < n; j++) {
            if (taken[j]) continue;
            if (idx == 0) { word[i] = alphabet[j]; taken[j] = 1; break; }
            idx--;
        }
    }
    word[k] = '\0';
    printf("Arrangement number %llu (k = %d): %s\n", num, k, word);
}

/* main */

int main(void)
{
    printf("=== Arrangements without repetition (numbering starts at %llu) ===\n", FIRST_NUMBER);
    input_alphabet();

    for (;;) {
        char buf[BUF_SIZE];
        printf("\nMenu:\n"
               "  1 - word -> number\n"
               "  2 - number -> word\n"
               "  3 - change alphabet\n"
               "  0 - exit\n"
               "Your choice: ");
        int r = read_line(buf, sizeof buf);
        if (r == 0) { printf("\n"); break; }
        if (r < 0) { printf("Error: the input line is too long.\n"); continue; }

        if (strcmp(buf, "1") == 0)      word_to_number();
        else if (strcmp(buf, "2") == 0) number_to_word();
        else if (strcmp(buf, "3") == 0) input_alphabet();
        else if (strcmp(buf, "0") == 0) break;
        else printf("Error: unknown menu item \"%s\". Enter 1, 2, 3 or 0.\n", buf);
    }
    return 0;
}
