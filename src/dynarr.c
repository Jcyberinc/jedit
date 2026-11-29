#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "dynarr.h"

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

void charArrAppendString(CharArr *array, char *string, int offset) {
  int length = strlen(string);
  for (int i = 0; i < length; i++) {
    charArrInsert(array, i + offset, string[i]);
  }
}

char charArrGet(CharArr array, int index) {
  return array.chars[index];
}

char* charArrContents(CharArr array) {
  return array.chars;
}
