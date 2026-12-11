#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include "dynarrs.h"
#include "file_ops.h"

void insert_from_input(FILE *f) {
  StringArr input = stringArrFromInput();
  fprintf(f, "%s", stringArrContents(input));
  stringArrFree(&input);
}

void append_text(FILE *f) {
  printf("> ");
  fseek(f, 0L, SEEK_END);
  insert_from_input(f);
  fclose(f);
}

void insert_line(FILE *f, int line, int destructive) {
  rewind(f);

  int i = 1;
  char buff[1024];
  long lastlinecur = 0;
  int done = 0;

  StringArr restoffile = emptyStringArrInit();

  while ((fgets(buff, 1024, f) != NULL) && (done != 1)) {
    if (line == i) {
      if (!destructive) stringArrAppend(&restoffile, buff);
      while (fgets(buff, 1024, f) != NULL) {
        stringArrAppend(&restoffile, buff);
      }
      fseek(f, lastlinecur, SEEK_SET);
      printf("> ");
      insert_from_input(f);
      char *restoffile_final = stringArrContents(restoffile);
      fprintf(f, "%s", restoffile_final);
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

void delete_line(FILE *f, int line) {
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
      char *restoffile_final = stringArrContents(restoffile);
      fprintf(f, "%s", restoffile_final);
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

void delete_final_line(FILE *f) {
  fseek(f, 0L, SEEK_END);
  long end = ftell(f);
  rewind(f);
  char buff[end + 1];
  int i = 1;
  while (fgets(buff, end, f) != NULL) {
    i++;
  }
  delete_line(f, i-1);
}

void view_contents(FILE *f, int line, int linecount) {
  fseek(f, 0L, SEEK_END);
  long end = ftell(f);
  rewind(f);
  char buff[end + 1];
  int i = 1;
  while (fgets(buff, end, f) != NULL) {
    if ((line == 0) || (line == i)) {
      if (linecount == 1) {
        printf("%4d  %s", i, buff);
      } else {
        printf("%s", buff);
      }
    }
    i++;
  }
  fclose(f);
}
