#ifndef JEDIT_H
#define JEDIT_H

typedef enum CMD CMD;

void cmdlist(); // Print list of valid commands

int cmdparse(char command[10]); // Match command string to integer representation

void cmdexecute(FILE *f, int command, int arg); // Do stuff based on the command

void infinite_append(FILE *f); // infinite append mode with a bunch of workarounds

void arrowparse(); // WIP: Handle arrow inputs for command line history buffer

#endif
