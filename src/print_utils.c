#include "print_utils.h"
#include "helpers.h"
#include <stdlib.h>

void printONorOFF(bool mode) {
  if (mode) {
    printf("ON\n");
  } else {
    printf("OFF\n");
  }
}

void printWeb(Org *web, int numOrgs) {
  for (int i = 0; i < numOrgs; ++i) {
    printf("(%d) %s", i, web[i].name);
    if (web[i].numPrey > 0) {
      printf(" eats");
      for (int j = 0; j < web[i].numPrey - 1; ++j) {
        printf(" %s,", web[web[i].prey[j]].name);
      }
      printf(" %s", web[web[i].prey[web[i].numPrey - 1]].name);
    }
    printf("\n");
  }
}

void printApex(Org *web, int numOrgs) {
  int predCount[numOrgs]; // creates an array to hold the predator count of each
                          // organism
  create_zero_arr(predCount, numOrgs);
  for (int i = 0; i < numOrgs; ++i) {
    for (int j = 0; j < web[i].numPrey; ++j) {
      predCount[web[i].prey[j]]++;
    }
  }
  for (int i = 0; i < numOrgs; ++i) {
    if (predCount[i] == 0) {
      printf("%s\n", web[i].name); // prints all organisms that have 0 predators
    }
  }
}

void printProducers(Org *web, int numOrgs) {
  for (int i = 0; i < numOrgs; ++i) {
    if (web[i].numPrey == 0) {
      printf("%s\n", web[i].name);
    }
  }
}

void printFlex(Org *web, int numOrgs) {
  int maxNumPrey = web[0].numPrey;
  int maxCount = 0;
  for (int i = 1; i < numOrgs; ++i) {
    if (web[i].numPrey > maxNumPrey) {
      maxNumPrey = web[i].numPrey;
    }
  }
  for (int i = 0; i < numOrgs; ++i) {
    if (web[i].numPrey == maxNumPrey)
      printf("%s\n", web[i].name);
  }
}

void printTastiest(Org *web, int numOrgs) {
  int predCount[numOrgs];
  create_zero_arr(predCount, numOrgs);
  for (int i = 0; i < numOrgs; ++i) {
    for (int j = 0; j < web[i].numPrey; ++j) {
      predCount[web[i].prey[j]]++;
    }
  }
  int predMax = predCount[0];
  for (int i = 1; i < numOrgs; ++i) {
    if (predCount[i] > predMax) {
      predMax = predCount[i];
    }
  }
  for (int i = 0; i < numOrgs; ++i) {
    if (predCount[i] == predMax) {
      printf("%s\n", web[i].name);
    }
  }
}

void printHeights(Org *web, int numOrgs) {
  int *heightsArr = calcHeights(web, numOrgs);
  for (int i = 0; i < numOrgs; ++i) {
    printf("%s - %d\n", web[i].name, heightsArr[i]);
  }
  free(heightsArr);
}

void printVoreTypes(const Org *web, int numOrgs) {
  char types[4][11] = {"Producers", "Herbivores", "Omnivores", "Carnivores"};
  bool **typesArr = classifyVoreTypes(web, numOrgs);
  for (int i = 0; i < 4; ++i) {
    printf("%s: \n", types[i]);
    for (int j = 0; j < numOrgs; ++j) {
      if (typesArr[i][j]) {
        printf("%s\n", web[j].name);
      }
    }
  }
  for (int i = 0; i < 4; ++i) {
    free(typesArr[i]);
  }
}
void printUpdated(bool modified) {
  if (modified) {
    printf("UPDATED: ");
  }
}

void displayAll(Org *web, int numOrgs, bool modified) {
  printf("Displaying characteristics for the UPDATED food web...\n");

  printUpdated(modified);
  printf("Food Web Predators & Prey:\n");
  printWeb(web, numOrgs);
  printf("\n");

  printUpdated(modified);
  printf("Apex Predators:\n");
  printApex(web, numOrgs);

  printUpdated(modified);
  printf("Producers:\n");
  printProducers(web, numOrgs);
  printf("\n");

  printUpdated(modified);
  printf("Most Flexible Eaters:\n");
  printFlex(web, numOrgs);
  printf("\n");

  printUpdated(modified);
  printf("Tastiest Food:\n");
  printTastiest(web, numOrgs);
  printf("\n");

  printUpdated(modified);
  printf("Food Web Heights:\n");
  printHeights(web, numOrgs);
  //                producer to each organism
  printf("\n");

  printUpdated(modified);
  printf("Vore Types:\n");
  printVoreTypes(web, numOrgs);
  //                (producers, herbivores, omnivores, & carnivores)
  printf("\n");
}
