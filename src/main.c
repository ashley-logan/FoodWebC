#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "helpers.h"
#include "print_utils.h"
#include "web.h"

int main(int argc, char *argv[]) {

  // -----------------------------------------------------------------------------------------------------
  // TODO (Task 1): add comments to the main application to show understanding
  //  DO NOT MODIFY THE CODE BENEATH THIS COMMENT (except for debugging purposes
  //  and adding comments). The code in main() represents the primary
  //  application, which has been provided for you. There are many calls to
  //  functions that you must write above. Read through the code below,
  //  understand how it works, check how functions are called, and add relevant
  //  comments to show your understanding. However, no changes should be made to
  //  the code in main(). You can put in debugging print statements, but those
  //  should be removed or commented out prior to submitting to the autograder.
  // -----------------------------------------------------------------------------------------------------

  bool basicMode = false;
  bool debugMode = false;
  bool quietMode = false;

  if (!setModes(argc, argv, &basicMode, &debugMode, &quietMode)) {
    printf("Invalid command-line argument. Terminating program...\n");
    return 1;
  }

  printf("Program Settings:\n");
  printf("  basic mode = ");
  printONorOFF(basicMode);
  printf("  debug mode = ");
  printONorOFF(debugMode);
  printf("  quiet mode = ");
  printONorOFF(quietMode);
  printf("\n");

  int numOrgs = 0;
  printf("Welcome to the Food Web Application\n\n");
  printf("--------------------------------\n\n");

  Org *web = NULL;

  printf("Building the initial food web...\n");

  if (!quietMode)
    printf("Enter the name for an organism in the web (or enter DONE): ");
  char tempName[20] = "";
  scanf("%s", tempName);
  if (!quietMode)
    printf("\n");
  while (strcmp(tempName, "DONE") != 0) {
    addOrgToWeb(&web, &numOrgs, tempName);
    if (debugMode) {
      printf("DEBUG MODE - added an organism:\n");
      printWeb(web, numOrgs);
      printf("\n");
    }
    if (!quietMode)
      printf("Enter the name for an organism in the web (or enter DONE): ");
    scanf("%s", tempName);
    if (!quietMode)
      printf("\n");
  }
  if (!quietMode)
    printf("\n");

  if (!quietMode)
    printf("Enter the pair of indices for a predator/prey relation.\n");
  if (!quietMode)
    printf("Enter any invalid index when done (-1 2, 0 -9, 3 3, etc.).\n");
  if (!quietMode)
    printf("The format is <predator index> <prey index>: ");

  int predInd, preyInd;
  scanf("%d %d", &predInd, &preyInd);
  if (!quietMode)
    printf("\n");

  while (predInd >= 0 && preyInd >= 0 && predInd < numOrgs &&
         preyInd < numOrgs && predInd != preyInd) {
    addRelationToWeb(web, numOrgs, predInd, preyInd);
    if (debugMode) {
      printf("DEBUG MODE - added a relation:\n");
      printWeb(web, numOrgs);
      printf("\n");
    }
    if (!quietMode)
      printf("Enter the pair of indices for a predator/prey relation.\n");
    if (!quietMode)
      printf("Enter any invalid index when done (-1 2, 0 -9, 3 3, etc.).\n");
    if (!quietMode)
      printf("The format is <predator index> <prey index>: ");

    scanf("%d %d", &predInd, &preyInd);
    if (!quietMode)
      printf("\n");
  }
  printf("\n");

  printf("--------------------------------\n\n");
  printf("Initial food web complete.\n");
  printf("Displaying characteristics for the initial food web...\n");

  displayAll(web, numOrgs, false);

  if (!basicMode) {
    printf("--------------------------------\n\n");
    printf("Modifying the food web...\n\n");
    char opt = '?';

    while (opt != 'q') {
      if (!quietMode) {
        printf("Web modification options:\n");
        printf("   o = add a new organism (expansion)\n");
        printf("   r = add a new predator/prey relation (supplementation)\n");
        printf("   x = remove an organism (extinction)\n");
        printf("   p = print the updated food web\n");
        printf("   d = display ALL characteristics for the updated food web\n");
        printf("   q = quit\n");
        printf("Enter a character (o, r, x, p, d, or q): ");
      }
      scanf(" %c", &opt);
      if (!quietMode)
        printf("\n\n");

      if (opt == 'o') {
        char newName[20];
        if (!quietMode)
          printf("EXPANSION - enter the name for the new organism: ");
        scanf("%s", newName);
        if (!quietMode)
          printf("\n");
        printf("Species Expansion: %s\n", newName);
        addOrgToWeb(&web, &numOrgs, newName);
        printf("\n");

        if (debugMode) {
          printf("DEBUG MODE - added an organism:\n");
          printWeb(web, numOrgs);
          printf("\n");
        }

      } else if (opt == 'x') {
        int extInd;
        if (!quietMode)
          printf("EXTINCTION - enter the index for the extinct organism: ");
        scanf("%d", &extInd);
        if (!quietMode)
          printf("\n");
        if (extInd >= 0 && extInd < numOrgs) {
          printf("Species Extinction: %s\n", web[extInd].name);
          removeOrgFromWeb(&web, &numOrgs, extInd);
        } else {
          printf("Invalid index for species extinction\n");
        }
        printf("\n");

        if (debugMode) {
          printf("DEBUG MODE - removed an organism:\n");
          printWeb(web, numOrgs);
          printf("\n");
        }

      } else if (opt == 'r') {
        if (!quietMode)
          printf("SUPPLEMENTATION - enter the pair of indices for the new "
                 "predator/prey relation.\n");
        if (!quietMode)
          printf("The format is <predator index> <prey index>: ");
        scanf("%d %d", &predInd, &preyInd);
        if (!quietMode)
          printf("\n");

        if (addRelationToWeb(web, numOrgs, predInd, preyInd)) {
          printf("New Food Source: %s eats %s\n", web[predInd].name,
                 web[preyInd].name);
        };
        printf("\n");
        if (debugMode) {
          printf("DEBUG MODE - added a relation:\n");
          printWeb(web, numOrgs);
          printf("\n");
        }

      } else if (opt == 'p') {
        printf("UPDATED Food Web Predators & Prey:\n");
        printWeb(web, numOrgs);
        printf("\n");

      } else if (opt == 'd') {
        printf("Displaying characteristics for the UPDATED food web...\n\n");
        displayAll(web, numOrgs, true);
      }
      printf("--------------------------------\n\n");
    }
  }

  freeWeb(web, numOrgs);

  // printf("\n\n");

  return 0;
}
