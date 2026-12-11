#include <stdio.h>
#include <unistd.h>

void fun_print(char *string, int escape_code, int time) {
  int i = 0;
  while (string[i] != '\0') {
    printf("\e[%dm%c\e[0m", escape_code, string[i]);
    fflush(stdout);
    usleep(time*100);
    printf("\b%c", string[i]);
    i++;
  }
}
