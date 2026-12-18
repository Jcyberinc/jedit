#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "../dynarrs.h"

void grammar_check(FILE *f) {
  char *prompt = "Critique the grammar and spelling of the following text. Assign a grade from F to A+. Text:";
  StringArr file_contents = stringArrFromStream(f);
  fclose(f);
  char final_command[1000 + sizeof(stringArrContents(file_contents))];
  sprintf(final_command, "fm respond '%s%s'", prompt, stringArrContents(file_contents));
  system(final_command);
  stringArrFree(&file_contents);
}
