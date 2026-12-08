#ifndef JEDIT_H
#define JEDIT_H

typedef enum CMD CMD;

void cmdlist(); // Print list of valid commands

int cmdparse(char command[10]); // Match command string to integer representation

void cmdexecute(FILE *f, int command, int arg);

void arrowparse(); // WIP: Handle arrow inputs for command line history buffer

#endif
