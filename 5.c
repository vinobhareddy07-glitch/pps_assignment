#include <stdio.h>

#define MAX_PACKETS 40

enum
{
    OK = 0,
    ERR_NULL = 1,
    ERR_ID = 2,
    ERR_SIZE = 3
};

int processPacket(int id, int size,
                  int *error, int *acceptedChange)
{
    if (error == NULL || acceptedChange == NULL)
        return ERR_NULL;

    *error = OK;
    *acceptedChange = 0;

    if (id < 0 || id >= MAX_PACKETS)
    {
        *error = ERR_ID;
        return ERR_ID;
    }

    if (size < 0)
    {
        *error = ERR_SIZE;
        return ERR_SIZE;
    }

    *acceptedChange = 1;
    return OK;
}

int main(void)
{
    int id, size;
    int error, change;
    int accepted = 0;

    printf("Enter packet ID and size: ");

    if (scanf("%d %d", &id, &size) != 2)
    {
        printf("Invalid input.\n");
        return 1;
    }

    int result = processPacket(id, size, &error, &change);

    if (result == OK)
    {
        accepted += change;
        printf("Packet accepted.\n");
    }
    else
    {
        printf("Packet rejected. Error code = %d\n", error);
    }

    printf("Accepted packets = %d\n", accepted);

    return 0;
}