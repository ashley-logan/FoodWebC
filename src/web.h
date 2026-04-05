#ifndef WEB_H
#define WEB_H
#include <stdbool.h>

typedef struct Org_struct {
  char name[20];
  int *prey; // dynamic array of indices
  int numPrey;
} Org;

void addOrgToWeb(Org **pWeb, int *pNumOrgs, char *newOrgName);
bool addRelationToWeb(Org *web, int numOrgs, int predInd, int preyInd);
bool preyContainsOrg(const int *preyArr, int numPrey, int index);
void shiftPrey(Org *targetOrg, int targetIndex);
void updateName(Org *targetOrg, Org *web, int index);
bool removeOrgFromWeb(Org **pWeb, int *pNumOrgs, int index);
void freeWeb(Org *web, int numOrgs);
int recurHeight(Org *web, int currIndex, int numOrgs, int *heightsArr);
int *calcHeights(Org *web, int numOrgs);
bool **classifyProducers(const Org *web, int numOrgs);
bool **classifyVoreTypes(const Org *web, int numOrgs);
#endif
