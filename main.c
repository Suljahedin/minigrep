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

  int kapacitet = 1024;
  char *content = malloc(kapacitet * sizeof(char));
  if (content == NULL) {
    perror("malloc");
    fclose(f);
    return 1;
  }
  int lineNumber = 0;

  while (fgets(content, kapacitet, f) != NULL) {
    lineNumber++;
    char *result;
    size_t duzina = strlen(content);
    while (strchr(content, '\n') == NULL) {
      int novi_kapacitet = 2 * kapacitet;
      char *pomocni_content = realloc(content, novi_kapacitet * sizeof(char));
      if (pomocni_content == NULL) {
        perror("realloc");
        fclose(f);
        free(content);
        return 1;
      }
      content = pomocni_content;
      kapacitet = novi_kapacitet;
      if (fgets(content + duzina, novi_kapacitet - duzina, f) == NULL) {
        break;
      }
      duzina = strlen(content);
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
