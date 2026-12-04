#include <stdio.h>
#include <stdlib.h>
#include "zoo.h"

int main() {

    Zoo zoo;

    zoo.animals = NULL;
    zoo.count = 0;
    zoo.capacity = 0;

    loadZoo(&zoo);

    int choice;

    do {
        printf("\n========== ZOO ==========\n");
        printf("1. Показать всех животных\n");
        printf("2. Добавить животное\n");
        printf("3. Найти животное\n");
        printf("4. Удалить животное\n");
        printf("5. Изменить информацию\n");
        printf("6. Выход\n");

        printf("Выберите действие: ");
        scanf("%d", &choice);

        if (choice == 1) {

            printZoo(&zoo);

        } else if (choice == 2) {

            char name[50];
            char species[50];
            int age;
            float weight;

            printf("Введите имя: ");
            scanf("%49s", name);

            printf("Введите вид животного: ");
            scanf("%49s", species);

            printf("Введите возраст: ");
            scanf("%d", &age);

            printf("Введите вес: ");
            scanf("%f", &weight);

            addAnimal(&zoo, name, species, age, weight);
            saveZoo(&zoo);

        } else if (choice == 3) {

            char species[50];
            int age;

            printf("Введите вид животного: ");
            scanf("%49s", species);

            printf("Введите возраст: ");
            scanf("%d", &age);

            searchAnimal(&zoo, species, age);

        } else if (choice == 4) {

            int id;

            printf("Введите ID животного: ");
            scanf("%d", &id);

            deleteAnimal(&zoo, id);
            saveZoo(&zoo);

        } else if (choice == 5) {

            int id;
            char name[50];
            char species[50];
            int age;
            float weight;

            printf("Введите ID животного: ");
            scanf("%d", &id);

            printf("Новое имя: ");
            scanf("%49s", name);

            printf("Новый вид: ");
            scanf("%49s", species);

            printf("Новый возраст: ");
            scanf("%d", &age);

            printf("Новый вес: ");
            scanf("%f", &weight);

            editAnimal(&zoo, id, name, species, age, weight);
            saveZoo(&zoo);

        } else if (choice == 6) {

            saveZoo(&zoo);
            printf("Выход из программы...\n");

        } else {

            printf("Неправильный номер!\n");
        }

    } while (choice != 6);

    free(zoo.animals);

    return 0;
}
