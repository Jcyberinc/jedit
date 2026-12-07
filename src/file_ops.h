#ifndef FILE_OPS_H
#define FILE_OPS_H

void append_text(FILE *f);  // Append text to end of file

void view_contents(FILE *f, int linecount); // Print contents of file (0: no line count, 1: lines count visisble)

void view_line(FILE *f, int line); // Print the contents of a single line of file

void edit_line(FILE *f, int line); // Replace the contents of a given line

#endif
