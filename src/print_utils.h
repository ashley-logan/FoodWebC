#ifndef PRINT_UTILS_H
#define PRINT_UTILS_H

#include "web.h"
#include <stdbool.h>
#include <stdio.h>

void printONorOFF(bool mode);

void printWeb(Org *web, int numOrgs);

void printApex(Org *web, int numOrgs);

void printProducers(Org *web, int numOrgs);

void printFlex(Org *web, int numOrgs);

void printTastiest(Org *web, int numOrgs);

void printHeights(Org *web, int numOrgs);

void printVoreTypes(const Org *web, int numOrgs);

void printUpdated(bool modified);

void displayAll(Org *web, int numOrgs, bool modified);

#endif
