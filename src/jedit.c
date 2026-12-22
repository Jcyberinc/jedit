#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>

#include "jedit.h"
#include "file_ops.h"
#include "dynarrs.h"
#include "misc.h"
#include "command_input.h"

#ifdef MAC
#include <fcntl.h>
#endif

#ifdef EXPERIMENTAL
#include "exp/experimental.h"
#endif

// global int for stupid "infinite append" signal handler
volatile int end_inf = 0;

enum CMD {
  APPEND = 1,
  VIEW,
  VIEWLINE,
  EDIT,
  INSERT,
  DELETE,
  INFAPPEND,
#ifdef EXPERIMENTAL
  GRAMMARCHECK,
#endif
  PROGEXIT
};

void cmdlist() {
  printf("Valid commands:\n"
         "append\n"
         "view [0/1]\n"
         "edit [linenumber]\n"
         "insert [linenumber]\n"
         "delete [linenumber]\n"
         "viewline [linenumber] (alias: vl)\n"
         "infappend (alias: i)\n"
#ifdef EXPERIMENTAL
         "grammarcheck (alias: gc)\n"
#endif
         "exit\n");
}

int cmdparse(char command[10]) {
  if (strcmp(command, "append") == 0) {
    return APPEND;
  } else if (strcmp(command, "exit") == 0) {
    return PROGEXIT;
  } else if (strcmp(command, "view") == 0) {
    return VIEW;
  } else if ((strcmp(command, "viewline") == 0) || (strcmp(command, "vl") == 0)) {
    return VIEWLINE;
  } else if (strcmp(command, "edit") == 0) {
    return EDIT;
  } else if (strcmp(command, "insert") == 0) {
    return INSERT;
  } else if (strcmp(command, "delete") == 0) {
    return DELETE;
  } else if ((strcmp(command, "infappend") == 0) || (strcmp(command, "i") == 0)) {
    return INFAPPEND;
#ifdef EXPERIMENTAL
  } else if ((strcmp(command, "grammarcheck") == 0) || (strcmp(command, "gc") == 0)) {
    return GRAMMARCHECK;
#endif
  } else {
    return 0;
  }
}

void cmdexecute(FILE *f, int command, int arg) {
  switch (command) {
  case APPEND:
    append_text(f);
    break;
  case EDIT:
    (arg != 0) ? insert_line(f, arg, 1) : printf("provide a valid line number!\n");
    break;
  case INSERT:
    (arg != 0) ? insert_line(f, arg, 0) : printf("provide a valid line number!\n");
    break;
  case DELETE:
    (arg != 0) ? delete_line(f, arg) : printf("provide a valid line number!\n");
    break;
  case VIEW:
    ((arg == 1) || (arg == 0)) ? view_contents(f, 0, arg) : printf("Valid arguments are 0 and 1 (linecount disabled/enabled)\n");
    break;
  case VIEWLINE:
    view_contents(f, arg, 0);
    break;
  case INFAPPEND:
    infinite_append(f);
    break;
#ifdef EXPERIMENTAL
  case GRAMMARCHECK:
    grammar_check(f);
    break;
#endif
  case PROGEXIT:
    fclose(f);
    exit(0);
    break;
  default:
    cmdlist();
    break;
  }
}

int main(int argc, char *argv[]) {
  char command[10];
  int arg;

  CommandHistory cmds = ch_init();

  // Create file if needed
  FILE *f;
  if (!(access(argv[1], F_OK) == 0)) {
    if (!(f = fopen(argv[1], "w+"))) {
      printf("Invalid filepath\n"
             "Usage: jedit [file]\n");
      exit(1);
    }
  }

  fun_print("jedit> ", 2, 500);

  while (1) {
    CharArr input_arr = command_input(&cmds);
    char *input = charArrContents(input_arr);

    f = fopen(argv[1], "r+");

    arg = 0; // reset arg
    command[0] = '\0'; // and reset command buffer
    sscanf(input, "%s %d", command, &arg);
    cmdexecute(f, cmdparse(command), arg);

    charArrFree(&input_arr);

    // the stupid work around pt. 3 (if infinite mode was just ended, reset signal handler int and delete the errant final line)
    if (end_inf) {
      end_inf = 0;
      f = fopen(argv[1], "r+");
      delete_final_line(f);
    }

    fun_print("jedit> ", 2, 150);
  }

  return 0;
}

// the stupid work around pt. 2 (signal handler sets the end_inf (End Infinite) variable to 1, exiting the while loop in the actual function)
void infinite_append_signal_handler(int signum) {
  end_inf = 1;
}

void infinite_append(FILE *f) {
  // All of this nonsense gets the name of the file without me passing it because I'm LAZY!
  // Stolen from https://stackoverflow.com/questions/11221186/how-do-i-find-a-filename-given-a-file-pointer
  // Comments are my own explanation:
  int fd = fileno(f); // get file descriptor from FILE pointer
  int MAXSIZE = 0xFFF;
  char proclnk[0xFFF];
  char filename[0xFFF];
  ssize_t r;

  #ifndef MAC
    sprintf(proclnk, "/proc/self/fd/%d", fd); // set string, proclnk, to the symbolic link to the original file found in /proc/self/fd
    r = readlink(proclnk, filename, MAXSIZE); // set string, filename, to the path linked to by the link stored in proclnk
  #endif
  #ifdef MAC
    fcntl(fd, F_GETPATH, filename); // the above code does not work on macOS, this does. despite the fcntl() call existing on Linux, the F_GETPATH option is not available
  #endif

  // the stupid work around pt. 1 (register a signal so ctrl-c exits the mode)
  signal(SIGINT, &infinite_append_signal_handler);

  fun_print("Press Ctrl+C and then [ENTER] to exit infinite append mode!", 41, 100);
  printf("\n");

  while (!end_inf) {
    append_text(f);
    f = fopen(filename, "r+"); // file needs to be reopened because append_text() closes it
  }

  signal(SIGINT, SIG_DFL); // set the SIGINT handler back to the DeFauLt

  fclose(f);
}
