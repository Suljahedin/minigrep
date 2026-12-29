#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
  FILE *f = NULL;

  if (argc < 3) {
    printf("Error: You must include [search] and [file name]. \n");
    return 1;
  }

  f = fopen(argv[2], "r");
  if (f == NULL) {
    perror(argv[2]);
    return 1;
  }

  char content[1024];
  int lineNumber = 1;

  while (fgets(content, sizeof(content), f) != NULL) {
    printf("%d. %s", lineNumber++, content);
  }

  fclose(f);

  return 0;
}
