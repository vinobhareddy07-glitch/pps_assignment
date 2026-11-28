#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define SIZE 32

int isTokenChar(char c)
{
    return isalnum((unsigned char)c) || c == '_';
}

int hasExactToken(const char line[], const char tag[])
{
    size_t len = strlen(tag);
    const char *p = line;

    while ((p = strstr(p, tag)) != NULL)
    {
        int leftOK = (p == line) ||
                     !isTokenChar(*(p - 1));

        int rightOK = !isTokenChar(p[len]);

        if (leftOK && rightOK)
            return 1;

        p++;
    }

    return 0;
}

int main(void)
{
    char line[SIZE];
    char tag[SIZE];
    char classification[SIZE];

    printf("Enter log line (max 31 characters): ");
    if (fgets(line, sizeof(line), stdin) == NULL)
        return 1;

    if (strchr(line, '\n') == NULL)
    {
        printf("Input line too long.\n");
        return 1;
    }

    printf("Enter channel tag: ");
    if (fgets(tag, sizeof(tag), stdin) == NULL)
        return 1;

    tag[strcspn(tag, "\n")] = '\0';

    if (tag[0] == '\0' || strchr(tag, ' ') != NULL)
    {
        printf("Invalid tag.\n");
        return 1;
    }

    if (hasExactToken(line, tag))
        strcpy(classification, "MATCH");
    else
        strcpy(classification, "NO_MATCH");

    printf("Classification: %s\n", classification);

    return 0;
}