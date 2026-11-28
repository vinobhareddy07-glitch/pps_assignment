#include <stdio.h>

int isPrime(int n)
{
    if (n < 2)
        return 0;

    for (int d = 2; d <= n / d; d++)
    {
        if (n % d == 0)
            return 0;
    }

    return 1;
}

int main(void)
{
    int latency, interval = -1;

    printf("Enter latency bound: ");

    if (scanf("%d", &latency) != 1)
    {
        printf("Invalid input.\n");
        return 1;
    }

    int limit = latency < 1000 ? latency : 1000;

    for (int n = 2; n <= limit; n++)
    {
        if (isPrime(n))
        {
            interval = n;
            break;
        }
    }

    if (interval == -1)
        printf("No acceptable interval exists.\n");
    else
        printf("Smallest prime interval = %d\n", interval);

    return 0;
}