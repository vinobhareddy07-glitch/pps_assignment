#include <stdio.h>

#define CHANNELS 8
#define RECORDS 8
#define MISSING -9999

int main(void)
{
    int channel[CHANNELS];
    int traffic[RECORDS][CHANNELS];
    int total[CHANNELS] = {0};
    int valid[CHANNELS] = {0};
    int maxTraffic = 0;

    printf("Enter 8 channel IDs:\n");
    for (int j = 0; j < CHANNELS; j++)
        scanf("%d", &channel[j]);

    printf("Enter the 8x8 matrix (-9999 for missing):\n");

    for (int i = 0; i < RECORDS; i++)
    {
        for (int j = 0; j < CHANNELS; j++)
        {
            if (scanf("%d", &traffic[i][j]) != 1)
            {
                printf("Invalid input.\n");
                return 1;
            }
        }
    }

    for (int i = 0; i < RECORDS; i++)
    {
        for (int j = 0; j < CHANNELS; j++)
        {
            if (traffic[i][j] != MISSING)
            {
                total[j] += traffic[i][j];
                valid[j]++;
            }
        }
    }

    for (int j = 0; j < CHANNELS; j++)
    {
        if (valid[j] > 0 && total[j] > maxTraffic)
            maxTraffic = total[j];
    }

    if (maxTraffic == 0)
    {
        int any = 0;

        for (int j = 0; j < CHANNELS; j++)
            if (valid[j] > 0)
                any = 1;

        if (!any)
        {
            printf("No valid measurements.\n");
            return 0;
        }
    }

    printf("Busiest channel(s):\n");

    for (int j = 0; j < CHANNELS; j++)
    {
        if (valid[j] > 0 && total[j] == maxTraffic)
        {
            printf("Channel %d: Total traffic = %d\n",
                   channel[j], total[j]);
        }
    }

    return 0;
}