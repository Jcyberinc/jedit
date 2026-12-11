#ifndef FILE_OPS_H
#define FILE_OPS_H

void insert_from_input(FILE *f); // Inserts a line of text from the input at the current position of the cursor

void append_text(FILE *f);  // Append text to end of file

void view_contents(FILE *f, int line, int linecount); // Print contents of whole file, or a line from the file. linecount = (0: no line count, 1: lines count visisble)

void insert_line(FILE *f, int line, int destructive); // Change the contents of a given line. Destructive determines if current line is preserved or not.

void delete_line(FILE *f, int line); // Delete a line from the file

void delete_final_line(FILE *f); // Delete the final line from the file

#endif
