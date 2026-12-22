#ifndef DYNARRS_H
#define DYNARRS_H

typedef struct IntArr {
  int *ints;
  int capacity;
} IntArr;

IntArr intArrInit(int capacity);

void intArrInsert(IntArr *array, int index, int i);

void intArrPush(IntArr *array, int i);

int intArrGet(IntArr array, int index);

void intArrFree(IntArr *array);

typedef struct CharArr {
  char *chars;
  int capacity;
} CharArr;

CharArr charArrInit(int capacity);

CharArr charArrStringInit(char *string);

void charArrInsert(CharArr *array, int index, char c);

void charArrInsertString(CharArr *array, char *string, int offset);

char charArrGet(CharArr array, int index);

void charArrReplace(CharArr *array, char *string);

char* charArrContents(CharArr array);

void charArrFree(CharArr *array);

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

void stringArrFree(StringArr *array);

StringArr stringArrFromStream(FILE *f);

StringArr stringArrFromInput();

#endif
