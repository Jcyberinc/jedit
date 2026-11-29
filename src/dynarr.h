#ifndef DYNARR_H
#define DYNARR_H

typedef struct CharArr {
  char *chars;
  int capacity;
} CharArr;

CharArr charArrInit(int capacity);

CharArr charArrStringInit(char *string);

void charArrInsert(CharArr *array, int index, char c);

void charArrAppendString(CharArr *array, char *string, int offset);

char charArrGet(CharArr array, int index);

char* charArrContents(CharArr array);

#endif
