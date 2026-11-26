#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>

#define APPEND 1
#define PROGEXIT 2
#define VIEW 3
#define EDIT 4

// TO_DO: FIX BUG WHEN EDITING LAST LINE


/* MASTER TO-DO LIST:

 1. Implement command history and arrow key navigation.
 2. Fix line edit logic.
 - Config file ~/.jedit/config
 - Make array sizes make sense (dynamic allocation and such)
 - Store commands as some sort of map and iterate over it where ideal.
 - Allow files to be listed and selected in program if file is not specified (ls and sel commands)
 - Termios based interactive edit mode.
 - Multi file operations?
 - Find and repalce
 - Clipboard
 - Undo

*/

void cmdlist(); // Print list of valid commands
void append_text(FILE *f);  // Append text to end of file
void view_contents(FILE *f, int linecount); // Print contents of file (0: no line count, 1: lines count visisble)
void edit_line(FILE *f, int line); // WIP: Replace the contents of a given line
int cmdparse(char command[50]); // Match command string to integer representation
void cmdexecute(FILE *f, int command, int arg);
void arrowparse(); // WIP: Handle arrow inputs for command line history buffer

void cmdlist() {
  printf("Valid commands:\nappend\nview (arg 1 displays line count)\nedit [linenumber]\nexit\n");
}

int cmdparse(char command[50]) {
  if (strcmp(command, "append") == 0) {
    return APPEND;
  } else if (strcmp(command, "exit") == 0) {
    return PROGEXIT;
  } else if (strcmp(command, "view") == 0) {
    return VIEW;
  } else if (strcmp(command, "edit") == 0) {
    return EDIT;
  } else {
    return 0;
  }
}

void cmdexecute(FILE *f, int command, int arg) {
    switch (command) {
    case APPEND:
      append_text(f);
      break;
    case PROGEXIT:
      fclose(f);
      exit(0);
      break;
    case VIEW:
      if ((arg == 1) || (arg == 0)) {
       view_contents(f, arg);
      } else {
        printf("Valid arguments are 0 and 1 (linecount disabled/enabled)\n");
      }
      break;
    case EDIT:
      if (arg == 0) {
        printf("provide a valid line number!\n");
      } else {
        edit_line(f, arg);
      }
      break;
    default:
      cmdlist();
      break;
    }
}

int main(int argc, char *argv[]) {
  FILE *f;
  char buffer[100];
  char command[50];
  int arg;
  printf("jedit> ");
  while (fgets(buffer, 100, stdin) != NULL) {
    if (access(argv[1], F_OK) == 0) {
      f = fopen(argv[1], "r+");
    } else {
      if (!(f = fopen(argv[1], "w+"))) {
        printf("Invalid filepath\n");
        exit(1);
      }
    }
    arg = 0;
    sscanf(buffer, "%s %d", command, &arg);

    cmdexecute(f, cmdparse(command), arg);

    printf("jedit> ");
  }
  fclose(f);
}

void edit_line(FILE *f, int line) {
  fseek(f, 0L, SEEK_END);
  long end = ftell(f);
  rewind(f);

  int i = 1;
  char buff[1000];
  long lastlinecur = 0;
  int done = 0;

  while ((fgets(buff, end, f) != NULL) && (done != 1)) {
    if (line == i) {
      char restoffile[10000];
      int roflength = 0;
      while (fgets(buff, end, f) != NULL) {
        printf(buff);
        sprintf(restoffile + roflength, "%s", buff);
        roflength = strlen(restoffile);
      }
      fseek(f, lastlinecur, SEEK_SET);
      printf("> ");
      char s[1000];
      fgets(s, 1000, stdin);
      fprintf(f, s);
      fprintf(f, restoffile);
      for (int i = 0; i < strlen(restoffile); i++) {
        restoffile[i] = -'\0';
      }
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

  fclose(f);
}

void view_contents(FILE *f, int linecount) {
  fseek(f, 0L, SEEK_END);
  long end = ftell(f);
  rewind(f);
  char buff[end + 1];
  int i = 1;
  while (fgets(buff, end, f) != NULL) {
    if (linecount == 1) {
      printf("%4d  %s", i, buff);
      i++;
    } else {
      printf("%s", buff);
    }
  }
  fclose(f);
}

void append_text(FILE *f) {
  printf("> ");
  fseek(f, 0L, SEEK_END);
  char s[1000];
  fgets(s, 1000, stdin);
  fprintf(f, s);
  fclose(f);
}


// TO-DO: Process arrow key presses and keep history of commands
/*
void arrowparse() {
    char c;
    char c2;
    char c3;
    static struct termios oldtio, newtio;
    tcgetattr(0, &oldtio);
    newtio = oldtio;
    newtio.c_lflag &= ~ICANON;
    newtio.c_lflag &= ~ECHO;
    tcsetattr(0, TCSANOW, &newtio);

    printf("Give text:\n");
    fflush(stdout);
    while (1) {
        c = getchar();

        // is this an escape sequence?
        if (c == 0x1b) {
            // "throw away" next two characters which specify escape sequence
            c2 = getchar();
            c3 = getchar();
            if (c2 == 0x5b) {
              switch (c3) {
              case 0x41:
                printf("Up\n");
                break;
              case 0x42:
                printf("Down\n");
                break;
              case 0x43:
                printf("Right\n");
                break;
              case 0x44:
                printf("Left\n");
                break;
              default:
                break;
              }
            };
            continue;
        }

	// if backspace
        if (c == 0x7f) {
            // go one char left
            printf("\b");
            // overwrite the char with whitespace
            printf(" ");
            // go back to "now removed char position"
            printf("\b");
            continue;
        }

	if (c == 'q') {
            break;
        }
	printf("%c", c);
    }
    printf("\n");
    tcsetattr(0, TCSANOW, &oldtio);

    return 0;
}
*/
