#ifndef ZOO_H
#define ZOO_H

typedef struct {
    int id;
    char name[50];
    char species[50];
    int age;
    float weight;
} Animal;

typedef struct {
    Animal* animals;
    int count;
    int capacity;
} Zoo;

void loadZoo(Zoo* zoo);
void saveZoo(Zoo* zoo);
void printZoo(Zoo* zoo);
void addAnimal(Zoo* zoo, char name[], char species[], int age, float weight);
void deleteAnimal(Zoo* zoo, int id);
void editAnimal(Zoo* zoo, int id, char name[], char species[], int age, float weight);
void searchAnimal(Zoo* zoo, char species[], int age);

#endif
