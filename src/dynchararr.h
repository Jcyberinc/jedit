#ifndef DYNCHARARR_H
#define DYNCHARARR_H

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

typedef struct StringArr {
  CharArr array;
  int length;
} StringArr;

StringArr emptyStringArrInit();

StringArr stringArrInit(char *string);

void stringArrPut(StringArr *array, char c);

void stringArrAppend(StringArr *array, char *string);

char stringArrGet(StringArr array, int index);

char* stringArrContents(StringArr array);

#endif
