#ifndef HELPERS_H
#define HELPERS_H
#include <stdbool.h>
bool setModes(int argc, char *argv[], bool *pBasicMode, bool *pDebugMode,
              bool *pQuietMode);
void create_zero_arr(int *arr, int size);

#endif