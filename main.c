#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[]) {
  FILE *f = NULL;

  if (argc < 3) {
    fprintf(stderr,
            "Usage: %s <pattern> <file>\n"
            "Search <file> for lines containing <pattern>.\n",
            argv[0]);
    return 1;
  }

  f = fopen(argv[2], "r");
  if (f == NULL) {
    perror(argv[2]);
    return 1;
  }

  int capacity = 1024;
  char *content = malloc(capacity * sizeof(char));
  if (content == NULL) {
    perror("malloc");
    fclose(f);
    return 1;
  }
  int lineNumber = 0;

  while (fgets(content, capacity, f) != NULL) {
    lineNumber++;
    char *result;
    size_t length = strlen(content);
    while (strchr(content, '\n') == NULL) {
      int new_capacity = 2 * capacity;
      char *new_content = realloc(content, new_capacity * sizeof(char));
      if (new_content == NULL) {
        perror("realloc");
        fclose(f);
        free(content);
        return 1;
      }
      content = new_content;
      capacity = new_capacity;
      if (fgets(content + length, new_capacity - length, f) == NULL) {
        break;
      }
      length = strlen(content);
    }
    result = strstr(content, argv[1]);
    if (result == NULL) {
      continue;
    }
    printf("%d: %s", lineNumber, content);
  }

  free(content);
  fclose(f);

  return 0;
}
