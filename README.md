# Food Web CLI Application

This FoodWeb program is a C application for creating and visualizing food webs. Users enter organism names, define predator–prey relationships, and modify the web through expansions, extinctions, and new relationships.

## Overview

The program builds a dynamic food‑web structure using user input. After organisms and relationships are entered, it displays characteristics of the resulting web and—unless run in basic mode—allows further modifications through a simple command menu.

Internally, the application manages a resizable array of organisms, tracks predator–prey links, and provides utilities for printing and analyzing the web. Memory is fully cleaned up on exit.

### Modes

The program supports three optional command‑line modes:

- Basic mode (-b, --basic) – Build the initial web only; skip modification menu
- Debug mode (-d, --debug) – Print internal state after each update
- Quiet mode (-q, --quiet) – Suppress prompts for streamlined scripted input

These modes allow the program to be used interactively, for debugging, or for automated testing.

## Key Capabilities

- Add organisms and predator–prey relationships

- Remove organisms and update the web accordingly

- Print the current food web structure

- Display computed characteristics of the ecosystem

- Dynamically modify the web unless basic mode is enabled

## Building

If the clang compiler is installed use the makefile commands to compile and run

```
make build

make run
```

Otherwise, if using a different compile like gcc

```
gcc -o foodWeb main.c web.c helpers.c print_utils.c

./foodWeb
```
