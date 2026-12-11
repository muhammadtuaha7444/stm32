// Exam 2023 Q10-Q12: no warning, memory dump, strings terminated by \0
#include <stdio.h>
#include "function2.h"

char message2[7] = {'H', 'e', 'l', 'l', 'o', ' ', '\0'};  // Q12: the missing \0
char message1[] = "world ";                               // "..." adds the \0 itself

int main()
{ int k;
  for (k = 0; k < 20; k++)                   // Q11: 20 bytes from message2
    printf("%02hhx ", *(char *)(message2 + k));
  printf("\n");
  my_display(message2);                      // now displays only "Hello "
  return 0;
}
