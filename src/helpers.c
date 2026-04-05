#include "helpers.h"
#include <stdio.h>

bool setModes(int argc, char *argv[], bool *pBasicMode, bool *pDebugMode,
              bool *pQuietMode) {
  // reads the command line arguments and sets the corresponding mode, checking
  // for duplicates
  for (int i = 1; i < argc; ++i) {
    if (argv[i][0] != '-') {
      printf("Invalid command-line argument. Terminating program...");
      return false;
    }
    switch (argv[i][1]) {
    case 'b':
      if (*pBasicMode) {
        printf("Invalid command-line argument. Terminating program...");
        return false;
      }
      *pBasicMode = true;
      break;
    case 'd':
      if (*pDebugMode) {
        printf("Invalid command-line argument. Terminating program...");
        return false;
      }
      *pDebugMode = true;
      break;
    case 'q':
      if (*pQuietMode) {
        printf("Invalid command-line argument. Terminating program...");
        return false;
      }
      *pQuietMode = true;
      break;
    default:
      printf("Invalid command-line argument. Terminating program...");
      return false;
    }
  }

  // TODO (Task 2): process command-line arguments & update basicMode,
  // debugMode, and quietMode
  //                using the passed-by-pointer parameters pBasicMode,
  //                pDebugMode, and pQuietMode
  //
  //      - default values: basicMode = FALSE, debugMode = FALSE, quietMode =
  //      FALSE
  //      - if basicMode = TRUE, then only build the initial web and analyze it;
  //      no modifications
  //      - if debugMode = TRUE, then print out full web as it is built &
  //      modified at each step
  //      - if quietMode = TRUE, then suppress printed user-input prompt
  //      messages
  //
  //      valid command-line arguments are "-b", "-d", and "-q" (and can only
  //      appear once); ALSO, allow full-word command-line arguments "-basic",
  //      "-debug", and "-quiet" by simply checking if the first two characters
  //      are "-b", "-d", and "-q", respectively.
  //      - set basicMode = TRUE if "-b" or "-basic" (or "-bas" or "-basicmode"
  //      etc. ) is present
  //      - set debugMode = TRUE if "-d" or "-debug" (or "-deb" or "-debugmode"
  //      etc. ) is present
  //      - set quietMode = TRUE if "-q" or "-quiet" (or "-qui" or "-quietmode"
  //      etc. ) is present
  //      - if an invalid OR duplicate command-line argument is present, return
  //      false from the
  //        function, which results in the program terminating immediately after
  //        the following print statment in main():
  //              "Invalid command-line argument. Terminating program..."
  //        otherwise, return true after updating the relevant passed-by-pointer
  //        mode parameters
  //
  //      once command-line arguments are processed, the program settings are
  //      printed in main()
  //      - Ex: if the program is run as "./a.out -q -b", then print
  //              Program Settings:
  //                basic mode = ON
  //                debug mode = OFF
  //                quiet mode = ON
  //      - Ex: if the program is run as "./a.out", then print
  //              Program Settings:
  //                basic mode = OFF
  //                debug mode = OFF
  //                quiet mode = OFF
  //

  return true; // update this return statement
}
void create_zero_arr(int *arr, int size) {
  for (int i = 0; i < size; ++i) {
    arr[i] = 0;
  }
}