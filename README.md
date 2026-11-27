Problem 9: Word and Text Analyzer
Repository: `Batch27_Team03_WordAndTextAnalyzer`  
Batch: 27  
Team Number: 3  
Team Members: Ishan, Tejas
---
1. Problem Statement
Develop a C-based text analysis tool that processes a sentence or phrase entered by the user and generates a comprehensive statistical report.
Requirements
Count total characters (including spaces), non-space characters, words, vowels, and consonants.
Identify the longest word in the sentence (stripping leading and trailing punctuation).
Check whether the given word or sentence is a palindrome, ignoring spaces, punctuation, and letter case.
Handle empty inputs, whitespace-only inputs, and standalone punctuation tokens gracefully.
---
2. Repository Structure
```text
Batch27_Team03_WordAndTextAnalyzer/
├── README.md
├── word_and_text_analyzer.c
└── presentation.pptx
```
---
3. Objectives and Features
Safe Buffer Input: Reads up to 999 characters safely using `fgets()` and strips the trailing newline character with `strcspn()`.
Edge-Case Validation: Detects empty inputs (`EOF`) and whitespace-only strings before processing.
Character & Letter Classification: Computes total characters, non-space characters, vowels (`a, e, i, o, u`), and consonants using `<ctype.h>` functions.
Smart Word & Longest-Word Detection: Uses `strspn()` with pointer arithmetic to skip spaces and trims leading/trailing punctuation (`!isalnum()`) so standalone punctuation (e.g., `!` or `---`) is not counted as a word.
Case-Insensitive Palindrome Verification: Employs a two-pointer algorithm (`left` and `right`) that ignores non-alphanumeric characters and compares letters case-insensitively (`YES`, `NO`, or `N/A` if no letters/digits exist).
---
4. Algorithm & Flowchart
Step-by-Step Algorithm
Start and prompt the user with `"Enter a text:"`.
Read input into `char text[1000]` using `fgets(text, 1000, stdin)`. If `NULL`, display an error message and exit with status `1`.
Remove the trailing newline using `text[strcspn(text, "\n")] = '\0'`.
Advance index `i` past any leading whitespace. If `text[i] == '\0'`, notify the user that the string is empty and exit with status `0`.
Compute `total = strlen(text)`.
Character Pass: Loop through `text` from index `0` to `'\0'`:
Increment `non_space` if `!isspace(text[i])`.
If `isalpha(text[i])`, increment `vowels` if `is_vowels(text[i])` is true; otherwise increment `consonants`.
Word & Longest-Word Pass: Scan through `text`:
Skip leading spaces via `i += strspn(text + i, " ")`.
Record word bounds `start` and `end` until the next whitespace character.
Trim non-alphanumeric characters from both ends (`start++` and `end--`).
If `start <= end`, increment `words`, calculate `len = end - start + 1`, and update `longest` if `len > longest_len`.
Palindrome Check (`palindrome(text)`):
Initialize `left = 0`, `right = strlen(s) - 1`, and `found = 0`.
Skip non-alphanumeric characters from both ends.
Compare `tolower(s[left])` and `tolower(s[right])`. Return `0` on mismatch; otherwise return `1` if `found == 1`, or `-1` (`N/A`) if no alphanumeric characters exist.
Print the formatted Text Statistics Report and End.
Program Flowchart
```text
                    +-----------------------+
                    |         START         |
                    +-----------+-----------+
                                |
                                v
                    +-----------------------+
                    | Read text via fgets() |
                    | Strip '\n' (strcspn) |
                    +-----------+-----------+
                                |
                                v
                     /---------------------\
                    /  Empty or Spaces Only? \
                    \          (Yes)         /
                     \---------+-----------/
                       |               |
                     (Yes)           (No)
                       |               |
                       v               v
            +----------------+   +-----------------------------+
            | Print Empty    |   | Pass 1: Count total chars,  |
            | Msg & Exit (0) |   | non-space, vowels,          |
            +----------------+   | consonants                  |
                                 +--------------+--------------+
                                                |
                                                v
                                 +-----------------------------+
                                 | Pass 2: Skip spaces via     |
                                 | strspn(), trim punctuation, |
                                 | count words & longest word  |
                                 +--------------+--------------+
                                                |
                                                v
                                 +-----------------------------+
                                 | Pass 3: Two-pointer         |
                                 | palindrome(text) check      |
                                 +--------------+--------------+
                                                |
                                                v
                                 +-----------------------------+
                                 | Display Formatted Text      |
                                 | Statistics Report           |
                                 +--------------+--------------+
                                                |
                                                v
                                 +-----------------------------+
                                 |             END             |
                                 +-----------------------------+
```
---
5. C Programming Concepts Used
1D Character Arrays (Strings): Fixed-size buffers (`char text[1000]`, `char longest[1000]`) for storing and manipulating null-terminated strings.
Modular Functions: Separate helper functions `is_vowels(char c)` and `palindrome(char s[])` for clean, reusable logic.
Standard String Library (`<string.h>`):
`strlen()` for calculating string length.
`strcspn()` for locating and removing the trailing `'\n'` newline character.
`strspn()` with pointer arithmetic (`text + i`) for skipping consecutive spaces.
Character Classification (`<ctype.h>`): `isspace()`, `isalpha()`, `isalnum()`, and `tolower()` for safe character checks and case normalization.
Standard I/O (`<stdio.h>`): `fgets()` for buffer-safe input reading and `printf()` for aligned tabular output.
Two-Pointer Technique & Boundary Trimming: Converging `left`/`right` and `start`/`end` indices to ignore punctuation without modifying the original input string.
---
6. How to Compile and Run
Compilation (GCC)
```bash
gcc -Wall -Wextra word_and_text_analyzer.c -o word_and_text_analyzer
```
Execution
Linux / macOS:
```bash
  ./word_and_text_analyzer
  ```
Windows (Command Prompt / PowerShell):
```powershell
  word_and_text_analyzer.exe
  ```
---
7. Sample Test Cases
Test Case 1: Standard Multi-Word Sentence
Input: `this is a text i hope you get this unique texxt`
Actual Output:
```text
  Enter a text:this is a text i hope you get this unique texxt

  ===== TEXT STATISTICS REPORT =====
  Input                    : "this is a text i hope you get this unique texxt"
  Total characters         : 47 (with spaces)
  Characters (no spaces)   : 37
  Words                    : 11
  Vowels                   : 16
  Consonants               : 21
  Longest word             : unique (6 characters)
  Palindrome check         : NO, it is not a palindrome
  ==================================
  ```
Test Case 2: Punctuation & Standalone Symbols
Input: `this, is ! what it is`
Actual Output:
```text
  Enter a text:this, is ! what it is

  ===== TEXT STATISTICS REPORT =====
  Input                    : "this, is ! what it is"
  Total characters         : 21 (with spaces)
  Characters (no spaces)   : 16
  Words                    : 5
  Vowels                   : 5
  Consonants               : 9
  Longest word             : this (4 characters)
  Palindrome check         : NO, it is not a palindrome
  ==================================
  ```
Test Case 3: Palindrome Sentence with Mixed Case & Punctuation
Input: `Madam, I'm Adam`
Expected & Actual Output:
```text
  Enter a text:Madam, I'm Adam

  ===== TEXT STATISTICS REPORT =====
  Input                    : "Madam, I'm Adam"
  Total characters         : 15 (with spaces)
  Characters (no spaces)   : 13
  Words                    : 3
  Vowels                   : 5
  Consonants               : 6
  Longest word             : Madam (5 characters)
  Palindrome check         : YES, it is a palindrome
  ==================================
  ```
Test Case 4: Punctuation-Only Input
Input: `!!! --- ???`
Expected & Actual Output:
```text
  Enter a text:!!! --- ???

  ===== TEXT STATISTICS REPORT =====
  Input                    : "!!! --- ???"
  Total characters         : 11 (with spaces)
  Characters (no spaces)   : 9
  Words                    : 0
  Vowels                   : 0
  Consonants               : 0
  Longest word             :  (0 characters)
  Palindrome check         : N/A (no letters or digits)
  ==================================
  ```
---
8. Team Contributions
Team Member	Responsibilities
Ishan	Input validation (`fgets`, `strcspn`), character/vowel/consonant counting, output formatting, and testing
Tejas	Word tokenization (`strspn`), punctuation boundary trimming, longest-word extraction, and two-pointer palindrome logic
