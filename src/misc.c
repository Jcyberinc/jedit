#include <stdio.h>
#include <unistd.h>

void fun_prompt(char *string, int time) {
  int i = 0;
  while (string[i] != '\0') {
    printf("\e[%dm%c\e[0m", 2, string[i]);
    fflush(stdout);
    usleep(time);
    printf("\b%c", string[i]);
    i++;
  }
}
