#include "web.h"
#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void addOrgToWeb(Org **pWeb, int *pNumOrgs, char *newOrgName) {
  Org *newPWeb =
      (Org *)malloc((*pNumOrgs + 1) *
                    sizeof(Org)); // allocates memory for a new web (array of
                                  // Orgs), increasing the size by one Org
  if (*pNumOrgs > 0) {
    // if web isn't empty, copies data from previous web into the memory
    // allocated for the new web
    memcpy(newPWeb, *pWeb, *pNumOrgs * sizeof(Org));
  }
  (*pNumOrgs)++; // increases the number of organisms by one
  newPWeb[(*pNumOrgs) - 1].prey = NULL; // sets the new organism's prey to null
  newPWeb[(*pNumOrgs) - 1].numPrey =
      0; // sets the new organism's number of prey member to 0
  strcpy(newPWeb[(*pNumOrgs) - 1].name,
         newOrgName); // copies the name from the newOrgName argument into the
                      // new organism's name member
  free(*pWeb);        // frees the memory allocated for the old web
  *pWeb = newPWeb;    // sets the pointer to the current food web to the newly
                      // allocated food web

  // TODO (Task 3): add a new organism to the food web.
  //      Inputs:
  //          pWeb - a pointer to a dynamically allocated array of Orgs; i.e. a
  //          pointer to a pointer
  // malloc = memory allocation; ptr to memory = malloc(howManyBytes)
  // calloc = contiguous allocation of multiple blocks
  // realloc = grow an existing block of memory
  //          pNumOrgs - a passed-by-pointer parameter for the number of
  //          organisms = size of web[] newOrgName - a character array (i.e.
  //          string) for the name of the new organism
  //      Outputs:
  //          pWeb - the Org array must be reallocated on the heap to allow
  //          space for the new organism pNumOrgs - the number of organisms
  //          should increase by one to account for the new organism
  //
  //      Note...
  //      (1) web may be an empty Org array if there are no organisms in the
  //      food web yet;
  //          in this case, the input *pWeb should be NULL;
  //      (2) otherwise, a new heap allocation must be made to store all the
  //      Orgs in the web
  //          PLUS one additional Org space for the new organism; this
  //          reallocation step must be done with only a call to malloc (i.e.
  //          not realloc()); make sure to free the memory associated with the
  //          original web once the Orgs have been copied over to the new memory
  //          allocation;
  //      (3) the string copy function must be used to copy newOrgName to the
  //      web
  //          ex: strcpy((*pWeb)[0].name, newOrgName) // copies newOrgName to
  //          the name subitem of the Org at index 0
  //      (4) set default initial values for the prey subitem and numPrey for
  //      the new Org. (5) append the new organism to the back of the web array.

  return; // this void return statement is optional
}

bool addRelationToWeb(Org *web, int numOrgs, int predInd, int preyInd) {

  // TODO (Task 4): add a predator-prey relation to the food web.
  //      Inputs:
  //          web - a dynamically allocated array of Orgs, i.e. a pointer to an
  //          Org numOrgs - number of organisms = size of web[], passed-by-value
  //          predInd - predator index in web[]; an entry to its prey[] subitem
  //          will be added preyInd - prey index in web[]; will be added to
  //          predator's prey[] subitem
  //      Outputs:
  //          web - array is updated and implicitly returned (previously
  //          allocated on heap) bool return true if the new relation was
  //          successfully added to the web;
  //               return false if any issue occurs that prevents the new
  //               relation from being added
  //                  ex: if either the predator or prey index argument is not a
  //                  valid index of web[],
  //                      then print "Invalid predator and/or prey index. No
  //                      relation added to the food web." and immediately leave
  //                      the function with a false return.
  //                  ex: if the relation is already a part of the web,
  //                      then print "Duplicate predator/prey relation. No
  //                      relation added to the food web." and immediately leave
  //                      the function with a false return.
  if (predInd >= numOrgs || preyInd >= numOrgs) {
    // checks index validity
    printf("Invalid predator and/or prey index. No relation added to the food "
           "web.");
    return false;
  }

  for (int i = 0; i < web[predInd].numPrey; ++i) {
    if (web[predInd].prey[i] == preyInd) {
      // check for duplicates
      printf("Duplicate predator/prey relation. No relation added to the food "
             "web.");
      return false;
    }
  }
  int newPreySize;
  newPreySize =
      (web[predInd].numPrey + 1) *
      sizeof(int); // initializes the amount of bytes needed for the prey array
  int *newPreyArr = (int *)malloc(
      newPreySize); // allocates memory for the predator's expanded prey array

  memcpy(newPreyArr, web[predInd].prey,
         web[predInd].numPrey *
             sizeof(int)); // move prey array into new new allocation with one
                           // more space for an index
  free(web[predInd].prey); // free the memory that was held by the predator's
                           // previous prey array
  newPreyArr[web[predInd].numPrey] =
      preyInd; // set the last element in the predator's new prey array to the
               // index of its new prey
  web[predInd].numPrey++; // increase the predator's number of prey by one
  web[predInd].prey =
      newPreyArr; // set the predator's prey array to the newly created array
  //      For the predator-prey relation...
  //      (1) if the predator's prey[] array is empty, the prey subitem will be
  //      NULL;
  //          in this case, allocate memory for one index;
  //      (2) otherwise, reallocate predator's prey[] array to allow one
  //      additional index;
  //          this reallocation step must be done with only a call to malloc
  //          (i.e. not realloc()); make sure to free the memory associated with
  //          the original prey[] array once the prey indices have been copied
  //          over to the new memory allocation;
  //      (3) append the prey index as the last element of the predator's prey[]
  //      array; (4) update the numPrey subitem for the predator appropriately.

  return true;
}

bool preyContainsOrg(const int *preyArr, int numPrey, int index) {
  // checks an organism's prey array for the existance of a certain organism
  // (by index) Inputs:
  //  targetOrg - pointer to the organism being checked (read-only)
  //  index - the index that is being checked for int the organism's prey
  //  array
  for (int i = 0; i < numPrey; ++i) {
    if (preyArr[i] == index) {
      return true; // if org to remove is found in prey return true
    }
  }
  return false; // if org to remove isn't found in prey return false
}

void updatePrey(Org *targetOrg, int *oldPreyArr, int oldNumPrey,
                int targetIndex) {
  // sets the prey array for the target organism in the new web
  // Inputs:
  //  targetOrg - pointer to the organism getting a new prey array and number of
  //  prey oldPreyArr - pointer to the head of the organism's current prey array
  //  in the old web oldNumPrey - the organism's current number of prey in the
  //  old web targetIndex - the index of the organism to be removed in the old
  //  web

  if (!preyContainsOrg(oldPreyArr, oldNumPrey, targetIndex)) {
    // if the prey array doesn't contain the index of the organism to be
    // removed:
    targetOrg->prey =
        oldPreyArr; // set the prey array in the new web to the old prey array
    targetOrg->numPrey = oldNumPrey; // set the number of prey in the new web to
                                     // the old number of prey
    return;
  }

  if (oldNumPrey == 1) {
    // case where organism's only prey is the organism to be removed
    targetOrg->prey = NULL;
    targetOrg->numPrey = 0;
    return;
  }

  // if the prey array does contain the index of the organism to be removed:
  targetOrg->prey =
      malloc((oldNumPrey - 1) *
             sizeof(int)); // allocated space for a new prey array with one less
                           // organism than the old array
  targetOrg->numPrey =
      oldNumPrey -
      1; // set the nunber of prey to reflect the removal of an organism
  int *traversePtr = targetOrg->prey; // create a traversal pointer that will
                                      // update the new prey array
  for (int i = 0; i < oldNumPrey; ++i) {
    if (i == targetIndex) {
      // if i is the index of the deprecated organism, don't add it to the new
      // prey array
      continue;
    }
    *traversePtr = oldPreyArr[i]; // otherwise set the current element to the
                                  // organism in the old array
    traversePtr++; // increment the pointer to move to the next element
  }
  free(oldPreyArr); // free the memeory allocated to the old prey array
}

void shiftPrey(Org *targetOrg, int targetIndex) {
  // shifts the prey indexes of the organism left by one if the prey's index was
  // effcted by the removal of an organisim
  for (int i = 0; i < targetOrg->numPrey; ++i) {
    if (targetOrg->prey[i] > targetIndex) {
      targetOrg->prey[i]--;
    }
  }
}

void updateName(Org *targetOrg, Org *web, int index) {
  strcpy(targetOrg->name, web[index].name);
}

bool removeOrgFromWeb(Org **pWeb, int *pNumOrgs, int index) {
  if (index < 0 || index >= *pNumOrgs) {
    // verify that the index exists in the current web
    printf("Invalid extinction index. No organism removed from the food web.");
    return false;
  }

  if (*pNumOrgs == 1) {
    // if web only has one organism
    free((*pWeb)->prey); // free the prey array // free the character array
                         // holding its name
    free(*pWeb);         // free the web itself
    *pWeb = NULL;        // set the head of the web to null
    return true;
  }

  Org *newPWeb = (Org *)malloc((*pNumOrgs - 1) * sizeof(Org));
  Org *traversePtr = newPWeb;
  for (int i = 0; i < *pNumOrgs; ++i) {
    if (i == index) {
      continue;
    }
    updateName(traversePtr, *pWeb, i);
    updatePrey(traversePtr, (*pWeb)[i].prey, (*pWeb)[i].numPrey, index);
    shiftPrey(traversePtr, index);
    traversePtr++;
  }
  free(*pWeb);     // frees the memory of the old web
  (*pNumOrgs)--;   // decreased the number of organisms by one
  *pWeb = newPWeb; // sets the web pointer to the newly allocated web
  return true;
  // TODO (Task 7): remove the organism associated with [index] from web.
  //      Inputs:
  //          pWeb - a pointer to a dynamically allocated array of Orgs; i.e. a
  //          pointer to a pointer pNumOrgs - a passed-by-pointer parameter for
  //          the number of organisms = size of web[] index - organism index in
  //          the (*pWeb)[] array to remove
  //      Outputs:
  //          pWeb - the Org array must be reallocated with less memory once the
  //          organism is removed pNumOrgs - the number of organisms may
  //          decrease by one to account for the removed organism bool return
  //          true if the organism was successfully removed from the web;
  //               return false if any issue occurs that prevents the organism
  //               from being removed
  //                  ex: if the index argument is not a valid index of
  //                  (*pWeb)[],
  //                      then print "Invalid extinction index. No organism
  //                      removed from the food web." and immediately leave the
  //                      function with a false return.
  //
  //      Remember to do the following:
  //      1. remove organism at index from (*pWeb)[] - DO NOT use realloc(),
  //      instead...
  //          (a) free any malloc'd memory associated with organism at index;
  //          i.e. its prey[] subitem (b) malloc new space for the array with
  //          the new number of Orgs (c) copy all but one of the old array
  //          elements to the new array,
  //              some require shifting forward to overwrite the organism at
  //              index
  //          (d) free the old array
  //          (e) update the array pointer to the new array
  //          (f) update pNumOrgs
  //      2. remove index from all organisms' prey[] array subitems - DO NOT use
  //      realloc(), instead...
  //          (a) search for index in all organisms' prey[] arrays; when index
  //          is found:
  //                [i] malloc new space for the array with the new number of
  //                ints
  //               [ii] copy all but one of the old array elements to the new
  //               array,
  //                    keeping the same order some require shifting forward
  //              [iii] free the old array
  //               [iv] update the array pointer to the new array
  //                [v] update the numPrey subitem accordingly
  //          (b) update all organisms' prey[] elements that are greater than
  //          index,
  //              which have been shifted forward in the web array
  //
  //          Edge case: check the size array being malloc'ed;
  //                     for a web with only one organism and
  //                     that orgranism goes extinct,
  //                     instead of malloc'ing an empty array,
  //                     explicitly set the pointer to NULL;
  //                     see web allocation in main() as an example;
  //                     similarly, if a prey[] array becomes empty
  //                     due to extinction, explicitly set the pointer
  //                     to NULL, instead of malloc'ing an empty array

  // update this return statement
}

void freeWeb(Org *web, int numOrgs) {
  for (int i = 0; i < numOrgs; ++i) {
    free(web[i].prey);
  }
  free(web);
  // TODO (Task 5): free all malloc'd memory associated with web,
  //               to prevent potential leaks before program terminates
}

int recurHeight(Org *web, int currIndex, int numOrgs, int *heightsArr) {
  if (heightsArr[currIndex] != -1) {
    return heightsArr[currIndex];
  }
  int maxHeight = 0;
  for (int i = 0; i < web[currIndex].numPrey; ++i) {
    int orgHeight =
        recurHeight(web, web[currIndex].prey[i], numOrgs, heightsArr);
    if (orgHeight > maxHeight) {
      maxHeight = orgHeight;
    }
  }
  heightsArr[currIndex] = maxHeight + 1;
  return maxHeight + 1;
}

int *calcHeights(Org *web, int numOrgs) {
  int *heightsArr = malloc(sizeof(int) * numOrgs);
  for (int i = 0; i < numOrgs; ++i) {
    if (web[i].numPrey == 0) {
      heightsArr[i] = 0;
    } else {
      heightsArr[i] = -1;
    }
  }
  for (int i = 0; i < numOrgs; ++i) {
    recurHeight(web, i, numOrgs, heightsArr);
  }
  return heightsArr;
}

bool **classifyProducers(const Org *web, int numOrgs) {
  bool **typesArr =
      malloc(sizeof(bool *) * 4); // an array of four pointers to boolean arrays
  for (int i = 0; i < 4; ++i) {
    // array at index 0 represents producers, then 1 herbivores, then 2
    // omnivores, then finally 3 carnivores the index in each sub array
    // corresponds to the index of an organism in the main web if typesArr[1][3]
    // == true, that means the organism at index 3 in the main web is a
    // herbivore if typesArr[0][10] == false, that means the organism at index
    // 10 in the main web is not a producer
    typesArr[i] =
        malloc(sizeof(bool) * numOrgs); // creates each boolean array that will
                                        // represent the vore types
  }
  for (int i = 0; i < numOrgs; ++i) {
    typesArr[0][i] =
        web[i].numPrey ==
        0; // if the organism has no prey, then it must be a producer, so its
           // index in the producer array is set to true
  }
  return typesArr;
}

bool **classifyVoreTypes(const Org *web, int numOrgs) {
  bool **typesArr = classifyProducers(web, numOrgs);
  for (int i = 0; i < numOrgs;
       ++i) { // iterate through each organism in the food web
    bool hasPlants = false,
         hasAnimals = false; // flags that track whether if the organism has
                             // animal prey and plant prey seperately
    for (int j = 0; j < web[i].numPrey;
         ++j) { // iterate through the prey of the current organism
      // if the prey is a producer(plant) plant flag is changed, else animal
      // flag is changed
      hasPlants = typesArr[0][j];
      hasAnimals = !typesArr[0][j];
    }
    typesArr[1][i] =
        hasPlants && !hasAnimals; // if organism has plant prey and no animal
                                  // prey its classified as herbivore
    typesArr[2][i] =
        hasPlants && hasAnimals; // if organism has plant prey and animal prey
                                 // its classified as an omnivore
    typesArr[3][i] =
        !hasPlants && hasAnimals; // if organism has animal prey and no plant
                                  // prey its classified as a carnivore
    assert(typesArr[1][i] || typesArr[2][i] || typesArr[0][i] ||
           typesArr[3][i]); // makes sure every orgnaism has a designated type
  }
  return typesArr;
}
