#include <stdio.h>
#include <string.h>

int main()
{
    char code[5][100];
    int i, j, errors = 0;

    int braces = 0;
    int brackets = 0;
    int quotes = 0;

    printf("Enter 5 lines of C code:\n");

    for (i = 0; i < 5; i++)
    {
        fgets(code[i], 100, stdin);
    }

    printf("\n===== ERROR REPORT =====\n");

    for (i = 0; i < 5; i++)
    {
        int len = strlen(code[i]);
        int last = len - 1;
        int hasEqual = 0;
        int hasIf = (strstr(code[i], "if") != NULL);
        int isStatement = 0;

        // Check common errors
        for (j = 0; j < len; j++)
        {
            if (code[i][j] == '{')
                braces++;

            if (code[i][j] == '}')
                braces--;

            if (code[i][j] == '(')
                brackets++;

            if (code[i][j] == ')')
                brackets--;

            if (code[i][j] == '"')
                quotes++;

            // Detect assignment instead of comparison in if
            if (hasIf && code[i][j] == '=' &&
                code[i][j + 1] != '=' &&
                (j == 0 || (code[i][j - 1] != '=' &&
                code[i][j - 1] != '!' &&
                code[i][j - 1] != '<' &&
                code[i][j - 1] != '>')))
            {
                hasEqual = 1;
            }
        }

        if (hasEqual)
        {
            printf("Line %d: Use == instead of = in if condition\n", i + 1);
            errors++;
        }

        // Remove newline and trailing spaces
        while (last >= 0 &&
              (code[i][last] == '\n' ||
               code[i][last] == ' ' ||
               code[i][last] == '\t'))
        {
            last--;
        }

        // Check statements that normally need semicolons
        if (strncmp(code[i], "int ", 4) == 0 ||
            strncmp(code[i], "float ", 6) == 0 ||
            strncmp(code[i], "char ", 5) == 0 ||
            strstr(code[i], "printf") != NULL ||
            strstr(code[i], "scanf") != NULL ||
            strstr(code[i], "return") != NULL ||
            strstr(code[i], "=") != NULL)
        {
            isStatement = 1;
        }

        if (isStatement && last >= 0 &&
            code[i][last] != ';' &&
            code[i][last] != '{' &&
            code[i][last] != '}')
        {
            printf("Line %d: Possible missing semicolon\n", i + 1);
            errors++;
        }
    }

    // Check brackets and quotation marks
    if (braces != 0)
    {
        printf("Curly braces mismatch!\n");
        errors++;
    }

    if (brackets != 0)
    {
        printf("Parentheses mismatch!\n");
        errors++;
    }

    if (quotes % 2 != 0)
    {
        printf("Missing quotation mark!\n");
        errors++;
    }

    if (errors == 0)
        printf("No common errors found!\n");

    printf("\nTotal errors: %d\n", errors);

    return 0;
}