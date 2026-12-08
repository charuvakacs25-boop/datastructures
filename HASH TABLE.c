#include <stdio.h>
#include <stdlib.h>

#define MAX 100

struct Employee {
    int key;
    char name[50];
    int flag;
};

struct Employee HT[MAX];
int m;

int hashFunction(int key) {
    return key % m;
}

void initializeTable() {
    for (int i = 0; i < m; i++) {
        HT[i].flag = 0;
    }
}

void insert(int key, char name[]) {
    int index = hashFunction(key);
    int originalIndex = index;
    int i = 0;

    while (HT[index].flag == 1) {
        if (HT[index].key == key) {
            printf("Duplicate key %d not allowed!\n", key);
            return;
        }
        i++;
        index = (originalIndex + i) % m;

        if (index == originalIndex) {
            printf("Hash Table is full! Cannot insert record with key %d.\n", key);
            return;
        }
    }

    HT[index].key = key;
    snprintf(HT[index].name, sizeof(HT[index].name), "%s", name);
    HT[index].flag = 1;

    if (i > 0) {
        printf("Collision occurred! Key %d placed at address %02d after %d probe(s).\n", key, index, i);
    } else {
        printf("Key %d placed at address %02d.\n", key, index);
    }
}

void display() {
    printf("\n--- Hash Table Contents ---\n");
    printf("Address (L)\tKey (K)\t\tEmployee Name\n");
    printf("---------------------------------------------\n");
    for (int i = 0; i < m; i++) {
        if (HT[i].flag == 1) {
            printf("%02d\t\t%d\t\t%s\n", i, HT[i].key, HT[i].name);
        } else {
            printf("%02d\t\t[EMPTY]\t\t---\n", i);
        }
    }
    printf("---------------------------------------------\n");
}

int main() {
    int n, key;
    char name[50];

    printf("Enter the size of Hash Table (m <= 100): ");
    scanf("%d", &m);

    if (m <= 0 || m > MAX) {
        printf("Invalid table size! Please enter a value between 1 and 100.\n");
        return 1;
    }

    initializeTable();

    printf("Enter the number of employee records (N): ");
    scanf("%d", &n);

    if (n > m) {
        printf("Warning: Number of records exceeds Hash Table capacity. Only %d records will fit.\n", m);
    }

    for (int i = 0; i < n; i++) {
        printf("\nRecord %d:\n", i + 1);
        printf("Enter 4-digit Key: ");
        scanf("%d", &key);
        printf("Enter Employee Name: ");
        scanf(" %[^\n]", name);

        insert(key, name);
    }

    display();

    return 0;
}
