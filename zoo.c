#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "zoo.h"

void loadZoo(Zoo* zoo) {
    FILE* file = fopen("zoo.dat", "rb");

    if (!file) {
        return;
    }

    Animal a;

    while (fread(&a, sizeof(Animal), 1, file) == 1) {

        if (zoo->count == zoo->capacity) {
            int newCapacity = zoo->capacity + 5;

            Animal* temp = realloc(zoo->animals,
                                   newCapacity * sizeof(Animal));

            if (!temp) {
                printf("Ошибка выделения памяти!\n");
                break;
            }

            zoo->animals = temp;
            zoo->capacity = newCapacity;
        }

        zoo->animals[zoo->count] = a;
        zoo->count++;
    }

    fclose(file);
}

void saveZoo(Zoo* zoo) {
    FILE* file = fopen("zoo.dat", "wb");

    if (!file) {
        printf("Ошибка открытия файла!\n");
        return;
    }

    fwrite(zoo->animals, sizeof(Animal), zoo->count, file);

    fclose(file);
}

void printZoo(Zoo* zoo) {
    if (zoo->count == 0) {
        printf("Зоопарк пуст!\n");
        return;
    }

    for (int i = 0; i < zoo->count; i++) {
        printf("\nID: %d\n", zoo->animals[i].id);
        printf("Имя: %s\n", zoo->animals[i].name);
        printf("Вид: %s\n", zoo->animals[i].species);
        printf("Возраст: %d\n", zoo->animals[i].age);
        printf("Вес: %.2f\n", zoo->animals[i].weight);
    }
}

void addAnimal(Zoo* zoo, char name[], char species[],
               int age, float weight) {

    if (zoo->count == zoo->capacity) {
        int newCapacity = zoo->capacity + 5;

        Animal* temp = realloc(zoo->animals,
                               newCapacity * sizeof(Animal));

        if (!temp) {
            printf("Ошибка выделения памяти!\n");
            return;
        }

        zoo->animals = temp;
        zoo->capacity = newCapacity;
    }

    Animal a;
    int maxId = 0;

    for (int i = 0; i < zoo->count; i++) {
        if (zoo->animals[i].id > maxId) {
            maxId = zoo->animals[i].id;
        }
    }

    a.id = maxId + 1;

    strcpy(a.name, name);
    strcpy(a.species, species);

    a.age = age;
    a.weight = weight;

    zoo->animals[zoo->count] = a;
    zoo->count++;

    printf("Животное добавлено!\n");
}

void deleteAnimal(Zoo* zoo, int id) {

    for (int i = 0; i < zoo->count; i++) {

        if (zoo->animals[i].id == id) {

            for (int j = i; j < zoo->count - 1; j++) {
                zoo->animals[j] = zoo->animals[j + 1];
            }

            zoo->count--;

            printf("Животное удалено!\n");
            return;
        }
    }

    printf("Животное не найдено!\n");
}

void editAnimal(Zoo* zoo, int id, char name[],
                char species[], int age, float weight) {

    for (int i = 0; i < zoo->count; i++) {

        if (zoo->animals[i].id == id) {

            strcpy(zoo->animals[i].name, name);
            strcpy(zoo->animals[i].species, species);

            zoo->animals[i].age = age;
            zoo->animals[i].weight = weight;

            printf("Данные изменены!\n");
            return;
        }
    }

    printf("Животное не найдено!\n");
}

void searchAnimal(Zoo* zoo, char species[], int age) {

    int found = 0;

    for (int i = 0; i < zoo->count; i++) {

        if (strcmp(zoo->animals[i].species, species) == 0 &&
            zoo->animals[i].age == age) {

            printf("\nID: %d\n", zoo->animals[i].id);
            printf("Имя: %s\n", zoo->animals[i].name);
            printf("Вид: %s\n", zoo->animals[i].species);
            printf("Возраст: %d\n", zoo->animals[i].age);
            printf("Вес: %.2f\n", zoo->animals[i].weight);

            found = 1;
        }
    }

    if (!found) {
        printf("Животные не найдены!\n");
    }
}
