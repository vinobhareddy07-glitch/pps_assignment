#include <stdio.h>

int main(void)
{
    int id, feedback;
    int records = 0, totalFailures = 0;
    int burstFailures;
    int valid;
    int recordLimit = 100;

    while (recordLimit-- > 0)
    {
        printf("Enter record ID (-9999 to stop): ");

        if (scanf("%d", &id) != 1)
        {
            printf("Invalid record ID.\n");
            break;
        }

        if (id == -9999)
            break;

        if (id < 0)
        {
            printf("Rejected record ID.\n");
            continue;
        }

        burstFailures = 0;
        valid = 1;

        while (burstFailures < 4)
        {
            printf("Enter feedback (1, 0, -1): ");

            if (scanf("%d", &feedback) != 1)
            {
                valid = 0;
                break;
            }

            if (feedback == 1)
            {
                break;
            }
            else if (feedback == 0)
            {
                burstFailures++;
            }
            else if (feedback == -1)
            {
                valid = 0;
                break;
            }
            else
            {
                valid = 0;
                break;
            }
        }

        if (valid)
        {
            records++;
            totalFailures += burstFailures;
            printf("Burst completed. Failures = %d\n",
                   burstFailures);
        }
        else
        {
            printf("Malformed feedback. Burst rejected.\n");
        }
    }

    printf("\nValid bursts = %d\n", records);
    printf("Total failures = %d\n", totalFailures);

    return 0;
}