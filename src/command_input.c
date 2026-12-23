#include <stdio.h>
#include <termios.h>
#include <string.h>

#include "command_input.h"
#include "dynarrs.h"
#include "misc.h"

#define TERMSETUP(oldtio, newtio) ({\
  tcgetattr(0, &oldtio);\
  newtio = oldtio;\
  newtio.c_lflag &= ~ICANON;\
  newtio.c_lflag &= ~ECHO;\
  tcsetattr(0, TCSANOW, &newtio);\
})

#define CONTHANDLER(cc) ({\
  if (cc) {\
    cc = 0;\
    continue;\
  }\
})

void backspace_handler(int *cc, int *cur, char c) {
  if (c == 0x7f) {
    if ((*cur) > 0) {
      printf("\b");
      printf(" ");
      printf("\b");
      (*cur)--;
      *cc = 1;
    }
  }
  return;
}

void arrow_handler(int *cc, int *cur, int *max, char c) {
  char c2, c3;
  if (c == 0x1b) {
    c2 = getchar();
    c3 = getchar();
    if (c2 == 0x5b) {
      switch (c3) {
        case 0x43: //right
          if ((*cur) < (*max)) {
            printf("\e[1C");
            (*cur)++;
          }
          *cc = 1;
          break;
        case 0x44: //left
          if (*cur > 0) {
            printf("\e[1D");
            (*cur)--;
          }
          *cc = 1;
          break;
        default:
          break;
        }}
  return;
}}

CommandHistory ch_init() {
  CommandHistory cmds;
  cmds.text = charArrInit(2);
  cmds.indices = intArrInit(2);
  cmds.size = 0;
  intArrPush(&cmds.indices, 0);
  return cmds;
}

StringArr ch_access(CommandHistory cmds, int i) {
  if (i < cmds.size) {
    int index = intArrGet(cmds.indices, i);
    char *cmds_contents = charArrContents(cmds.text);
    char *final = &cmds_contents[index];
    return stringArrInit(final);
  }
}

void ch_push(CommandHistory *cmds, char *command) {
 int last_index = intArrGet(cmds->indices, 0);
  int i = last_index;
  char c = 'a';
  while (c != '\0') {
    c = charArrGet(cmds->text, i);
    i++;
  }
  charArrInsertString(&cmds->text, command, i);
  intArrPush(&cmds->indices, i);
  cmds->size++;
}

void replace_buffer(int *cur, int *max, CharArr *result, char *newcmd) {
  while ((*cur) < (*max)) {
    printf("\e[1C");
    (*cur)++;
  }
  while ((*cur) > 0) {
    printf("\b");
    printf(" ");
    printf("\b");
    (*cur)--;
  }
  *cur = strlen(newcmd) - 1;
  *max = strlen(newcmd) - 1;
  newcmd[strlen(newcmd) - 1] = '\0';
  fun_print(newcmd, 2, 150);
  charArrReplace(result, newcmd);
}

void command_arrow_handler(int *cc, int *cur, int *max, int *cmd_i, CharArr *result, char c, CommandHistory *cmds) {
  char c2, c3;
  if (c == 0x1b) {
    c2 = getchar();
    c3 = getchar();
    if (c2 == 0x5b) {
      switch (c3) {
        case 0x41: // up
          if ((*cmd_i) < cmds->size) {
            StringArr cmd = ch_access(*cmds, *cmd_i);
            if ((*cmd_i) != (cmds->size - 1)) (*cmd_i)++;
            replace_buffer(cur, max, result, stringArrContents(cmd));
            stringArrFree(&cmd);
          }
          *cc = 1;
          break;
        case 0x42: // down
          if ((*cmd_i) > 0) {
            (*cmd_i)--;
            StringArr cmd = ch_access(*cmds, *cmd_i);
            replace_buffer(cur, max, result, stringArrContents(cmd));
            stringArrFree(&cmd);
          }
          *cc = 1;
          break;
         case 0x43: // right
          if ((*cur) < (*max)) {
            printf("\e[1C");
            (*cur)++;
          }
          *cc = 1;
          break;
        case 0x44: // left
          if ((*cur) > 0) {
            printf("\e[1D");
            (*cur)--;
          }
          *cc = 1;
          break;
        default:
          break;
        }}
}}

CharArr deluxe_input() {
  CharArr result = charArrInit(2);
  char c;
  static struct termios oldtio, newtio;
  int cur = 0;
  int max = 0;
  int cc = 0;
  TERMSETUP(oldtio, newtio);
  while (1) {
    c = getchar();
    arrow_handler(&cc, &cur, &max, c);
    CONTHANDLER(cc);
    backspace_handler(&cc, &cur, c);
    CONTHANDLER(cc);
    // enter
    if ((c == 0x0A) || (c == 0x0D)) {
      charArrInsert(&result, max, '\n');
      charArrInsert(&result, max + 1, '\0');
      printf("\n");
      tcsetattr(0, TCSANOW, &oldtio);
      return result;
    }
    printf("%c", c);
    charArrInsert(&result, cur, c);
    cur++;
    if (cur > max) max++;
  }
  tcsetattr(0, TCSANOW, &oldtio);
  return result;
}

CharArr command_input(CommandHistory *cmds) {
  CharArr result = charArrInit(2);
  char c, c2, c3;
  static struct termios oldtio, newtio;
  TERMSETUP(oldtio, newtio);
  int cur = 0;
  int max = 0;
  int cmd_i = 0;
  int cc = 0;
  while (1) {
    c = getchar();
    command_arrow_handler(&cc, &cur, &max, &cmd_i, &result, c, cmds);
    CONTHANDLER(cc);
    backspace_handler(&cc, &cur, c);
    CONTHANDLER(cc);
    // enter
    if ((c == 0x0A) || (c == 0x0D)) {
      charArrInsert(&result, cur, '\n');
      charArrInsert(&result, cur + 1, '\0');
      printf("\n");
      tcsetattr(0, TCSANOW, &oldtio);
      ch_push(cmds, charArrContents(result));
      return result;
    }
    printf("%c", c);
    charArrInsert(&result, cur, c);
    cur++;
    if (cur > max) max++;
  }
  tcsetattr(0, TCSANOW, &oldtio);
  return result;
}
