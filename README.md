arrangement-ranker

A C program that ranks and unranks arrangements without repetition (k-permutations of an alphabet) in lexicographic order.

Given an alphabet of `n` distinct characters, an arrangement A(n,k) is a word of length k whose characters are all different. The program can:

1. Word → number: you enter an arrangement, it prints its position in the lexicographic ordering.
2. Number → word: you enter the length k and a number, it prints the arrangement with that number.

The alphabet is entered by the user at startup (and can be changed from the menu). The order of characters in the alphabet defines the lexicographic order, so cba as an alphabet reverses the usual ordering.

Build and run

gcc -Wall -Wextra -o arrangements arrangements.c ./arrangements

Any C99 compiler works (gcc, clang, MSVC).

Algorithm

Let A(m,t) = m·(m-1)·…·(m-t+1) be the number of arrangements of length t from m characters.

- Rank. For position i (from 0), count the unused characters that are smaller than the current one, multiply by A(n-i-1, k-i-1) and sum over all positions. The result is the 0-based rank.
- Unrank. For position i, divide the remaining rank by A(n-i-1, k-i-1). The quotient is the index of the character among the still unused ones, the remainder goes to the next position.

Input validation

All invalid input produces a message that says what is wrong (and where, when applicable):

- Alphabet: empty, longer than 20 characters, repeated character, space/control/non-ASCII character.
- Word: empty, longer than the alphabet, character not in the alphabet, repeated character.
- Length k and number: empty, negative, non-numeric, too large, out of the allowed range.
- Menu: unknown item, over-long line. End of input (EOF) exits cleanly.

Limitations

- At most 20 characters in the alphabet, so that A(20,20) ≈ 2.4·10¹⁸ fits into unsigned long long.
- ASCII characters only.
- Numbering starts at 1. To start at 0, change FIRST_NUMBER at the top of the source file.

License
MIT
