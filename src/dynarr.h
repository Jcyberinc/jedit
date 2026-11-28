#ifndef DYNARR_H
#define DYNARR_H

typedef struct CharArr CharArr;

CharArr charArrInit(int capacity);

CharArr charArrStringInit(char *string);

void charArrInsert(CharArr *array, int index, char c);

char charArrGet(CharArr array, int index);

char* charArrContents(CharArr array);

#endif
