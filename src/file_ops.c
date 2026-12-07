#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include "dynarrs.h"
#include "file_ops.h"

/* TO-DO:

replace current fgets stdin s[1000] routine with solution that accounts for lines over 1000 chars
maybe make buffer solution in view_contents more elegant

besides this, edit_line is good?


idea for how to deal with fgets problem,

make charArr func that takes a chararr and a buff of set length, size and stream
does the while loop and sets file to entirety of stream


*/


void edit_line(FILE *f, int line) {
  fseek(f, 0L, SEEK_END);
  long end = ftell(f);
  rewind(f);

  int i = 1;
  char buff[1024];
  long lastlinecur = 0;
  int done = 0;

  StringArr restoffile = emptyStringArrInit();

  while ((fgets(buff, 1024, f) != NULL) && (done != 1)) {
    if (line == i) {
      while (fgets(buff, 1024, f) != NULL) {
        stringArrAppend(&restoffile, buff);
      }
      fseek(f, lastlinecur, SEEK_SET);
      printf("> ");
      char s[1000];
      fgets(s, 1000, stdin);
      fprintf(f, s);
      char *restoffile_final = stringArrContents(restoffile);
      fprintf(f, restoffile_final);
      int pos = ftell(f);
      ftruncate(fileno(f), pos);
      done = 1;
    }
    lastlinecur = ftell(f);
    i++;
  }

  if (done == 0) {
    printf("provide a valid line number!\n");
  }

  stringArrFree(&restoffile);
  fclose(f);
}

void view_contents(FILE *f, int linecount) {
  fseek(f, 0L, SEEK_END);
  long end = ftell(f);
  rewind(f);
  char buff[end + 1];
  int i = 1;
  while (fgets(buff, end, f) != NULL) {
    if (linecount == 1) {
      printf("%4d  %s", i, buff);
      i++;
    } else {
      printf("%s", buff);
    }
  }
  fclose(f);
}

void view_line(FILE *f, int line) {
  fseek(f, 0L, SEEK_END);
  long end = ftell(f);
  rewind(f);
  char buff[end + 1];
  int i = 1;
  while (fgets(buff, end, f) != NULL) {
    if (i == line) {
      printf("%s", buff);
    }
    i++;
  }
  fclose(f);
}

void append_text(FILE *f) {
  printf("> ");
  fseek(f, 0L, SEEK_END);
  char s[1000];
  fgets(s, 1000, stdin);
  fprintf(f, s);
  fclose(f);
}

