#ifndef COMMAND_INPUT_H
#define COMMAND_INPUT_H
#include "dynarrs.h"

typedef struct CommandHistory {
  CharArr text;
  IntArr indices;
  int size;
} CommandHistory;

CharArr deluxe_input();

CharArr command_input(CommandHistory *cmds);

CommandHistory ch_init();

void ch_push(CommandHistory *cmds, char *command);

StringArr ch_access(CommandHistory cmds, int i);

#endif
