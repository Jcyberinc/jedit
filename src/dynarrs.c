#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "dynarrs.h"
#include "command_input.h"

// IntArr : Struct that contains an int pointer and its capacity, acts as a dyanmically sized array of ints that auto increases capacity when used with the following functions.

IntArr intArrInit(int capacity) {
  IntArr array;
  array.capacity = capacity;
  array.ints = calloc(capacity, sizeof(int));
  return array;
}

void intArrInsert(IntArr *array, int index, int i) {
  while (index >= array->capacity) {
    array->capacity = array->capacity * 2;
    array->ints = realloc(array->ints, array->capacity*sizeof(int));
  }
  array->ints[index] = i;
}

int intArrGet(IntArr array, int index) {
  return array.ints[index];
}

void intArrPush(IntArr *array, int i) {
  for (int j = array->capacity - 1; j >= 0; j--) {
    int n = intArrGet(*array, j);
    intArrInsert(array, j + 1, n);
  }
  intArrInsert(array, 0, i);
}

void intArrFree(IntArr *array) {
  free(array->ints);
  array->ints = NULL;
  array->capacity = 0;
}

// CharArr : Struct that contains a char pointer and its capacity, acts as a dynamically sized array of characters that auto increases capacity when used with the following functions.

CharArr charArrInit(int capacity) {
  CharArr array;
  array.capacity = capacity;
  array.chars = calloc(capacity, sizeof(char));
  return array;
}

CharArr charArrStringInit(char *string) {
  CharArr array;
  int i = 0;
  while(string[i] != '\0') {
    i++;
  }
  array.capacity = i+1;
  array.chars = calloc(i+1, sizeof(char));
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

void charArrInsertString(CharArr *array, char *string, int offset) {
  int length = strlen(string) + 1;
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

void charArrReplace(CharArr *array, char *string) {
  int length = strlen(string) + 1;
  for (int i = 0; i < length; i++) {
    charArrInsert(array, i, string[i]);
  }
  charArrInsert(array, length, '\0');
}

void charArrFree(CharArr *array) {
  free(array->chars);
  array->chars = NULL;
  array->capacity = 0;
}

// StringArr : Struct that contains a CharArr and a length integer. Assumes contents will always be a single string of length, length. The following functions interface with StringArrs.

StringArr emptyStringArrInit() {
  StringArr array;
  array.array = charArrInit(2);
  array.length = 0;
  return array;
}

StringArr stringArrInit(char *string) {
  StringArr array;
  array.array = charArrStringInit(string);
  array.length = strlen(charArrContents(array.array));
  return array;
}

void stringArrPut(StringArr *array, char c) {
  charArrInsert(&(array->array), array->length, c);
  array->length = array->length + 1;
  charArrInsert(&(array->array), array->length, '\0');
}

void stringArrAppend(StringArr *array, char *string) {
  int string_length = strlen(string);
  charArrInsertString(&(array->array), string, array->length);
  array->length = array->length + string_length;
  charArrInsert(&(array->array), array->length, '\0');
}

char stringArrGet(StringArr array, int index) {
  return charArrGet(array.array, index);
}

char* stringArrContents(StringArr array) {
  return charArrContents(array.array);
}

void stringArrFree(StringArr *array) {
  charArrFree(&(array->array));
  array->length = 0;
}

StringArr stringArrFromStream(FILE *f) {
  StringArr array = emptyStringArrInit();

  char buff[32];

  while (fgets(buff, 32, f) != NULL) {
    stringArrAppend(&array, buff);
  }

  return array;
}

StringArr stringArrFromInput() {
  StringArr array = emptyStringArrInit();

  char buff[32];

  while (fgets(buff, 32, stdin) != NULL) {
    stringArrAppend(&array, buff);
    for (int i = 0; i < 32; i++) {
      if (buff[i] == '\n') goto return_array;
    }
  }

  return_array:
  return array;
}
