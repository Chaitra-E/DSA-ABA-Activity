#include <stdio.h>

#define SIZE 10

int hashTable[SIZE];

void insert(int key)
{
    int index = key % SIZE;
    int i = 0;

    while (i < SIZE && hashTable[(index + i * i) % SIZE] != -1)
    {
        i++;
    }

    if (i < SIZE)
    {
        hashTable[(index + i * i) % SIZE] = key;
    }
    else
    {
        printf("Hash table is full!\n");
    }
}

void display()
{
    int i;

    printf("\nHash Table:\n");

    for (i = 0; i < SIZE; i++)
    {
        printf("%d -> %d\n", i, hashTable[i]);
    }
}

int main()
{
    int n, key, i;

    for (i = 0; i < SIZE; i++)
    {
        hashTable[i] = -1;
    }

    printf("Enter number of keys: ");
    scanf("%d", &n);

    printf("Enter keys:\n");

    for (i = 0; i < n; i++)
    {
        scanf("%d", &key);
        insert(key);
    }

    display();

    return 0;
}