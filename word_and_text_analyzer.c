#include <stdio.h>
#include <string.h>
#include <ctype.h>

int is_vowels(char c)
{
    c = tolower(c);
    return c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u';
}

int palindrome(char s[])
{
    int left = 0, right = strlen(s) - 1, found = 0;
    while (left <= right)
    {
        if (!isalnum(s[left]))
        {
            left++;
            continue;
        }
        if (!isalnum(s[right]))
        {
            right--;
            continue;
        }

        found = 1;

        if (tolower(s[left]) != tolower(s[right]))
            return 0;
        left++;
        right--;
    }
    return found ? 1 : -1;
}

int main(void)
{
    char text[1000];
    char longest[1000] = "";
    int longest_len = 0;
    int total, non_space = 0, vowels = 0, consonants = 0, words = 0, pal;
    int i = 0, start, end, len, k;

    printf("Enter a text:");

    if (fgets(text, 1000, stdin) == NULL)
    {
        printf("I thing your combination was intentional");
        return 1;
    }

    text[strcspn(text, "\n")] = '\0';

    while (text[i] != '\0' && isspace(text[i]))
        i++;
    if (text[i] == '\0')
    {
        printf("You input an empty string. Are you sure you keyboard is working");
        return 0;
    }

    total = strlen(text);

    for (i = 0; text[i] != '\0'; i++)
    {
        if (!isspace(text[i]))
            non_space++;
        if (isalpha(text[i]))
        {
            if (is_vowels(text[i]))
                vowels++;
            else
                consonants++;
        }
    }

    for (i = 0; text[i] != '\0';)
    {

        i += strspn(text + i, " ");
        if (text[i] == '\0')
            break;

        start = i;
        while (text[i] != '\0' && !isspace(text[i]))
            i++;
        end = i - 1;

        while (start <= end && !isalnum(text[start]))
            start++;
        while (end >= start && !isalnum(text[end]))
            end--;

        if (start <= end)
        {
            words++;
            len = end - start + 1;
            if (len > longest_len)
            {
                longest_len = len;
                for (k = 0; k < len; k++)
                {
                    longest[k] = text[start + k];
                }
                longest[len] = '\0';
            }
        }
    }

    pal = palindrome(text);

    printf("\n===== TEXT STATISTICS REPORT =====\n");
    printf("Input                    : \"%s\"\n", text);
    printf("Total characters         : %d (with spaces)\n", total);
    printf("Characters (no spaces)   : %d\n", non_space);
    printf("Words                    : %d\n", words);
    printf("Vowels                   : %d\n", vowels);
    printf("Consonants               : %d\n", consonants);
    printf("Longest word             : %s (%d characters)\n", longest, longest_len);
    printf("Palindrome check         : ");
    if (pal == 1)
        printf("YES, it is a palindrome\n");
    else if (pal == 0)
        printf("NO, it is not a palindrome\n");
    else
        printf("N/A (no letters or digits)\n");
    printf("==================================\n");
}