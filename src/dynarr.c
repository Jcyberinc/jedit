#include <stdio.h>
#include <stdlib.h>
#include "dynarr.h"

struct CharArr {
  char *chars;
  int capacity;
};

CharArr charArrInit(int capacity) {
  CharArr array;
  array.capacity = capacity;
  array.chars = malloc(capacity*sizeof(char));
  return array;
}

CharArr charArrStringInit(char *string) {
  CharArr array;
  int i = 0;
  while(string[i] != '\0') {
    i++;
  }
  array.capacity = i+1;
  array.chars = malloc((i+1)*sizeof(char));
  i = 0;
  while(string[i] != '\0') {
    array.chars[i] = string[i];
    i++;
  }
  array.chars[i] = '\0';
  return array;
}

void charArrInsert(CharArr *array, int index, char c) {
  while (index >= array->capacity) {
    array->capacity = array->capacity * 2;
    array->chars = realloc(array->chars, array->capacity*sizeof(char));
  }
  array->chars[index] = c;
}

char charArrGet(CharArr array, int index) {
  return array.chars[index];
}

char* charArrContents(CharArr array) {
  return array.chars;
}
