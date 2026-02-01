#include <stdio.h>
#include <stdlib.h>

#define MAX_LINE 2048 // assume each file has max 2048 lines
                    
char* word_match(const char* haystack, const char *needle) {
  if (!*needle) 
    return (char*)haystack;
  for (int i = 0; haystack[i] != '\0'; i++) {
    int cur = 0;
    while (haystack[i + cur] == needle[cur] && needle[cur] != '\0')
      cur++;

    if (needle[cur] == '\0') return (char*)&haystack[i];
  }

  return NULL; // no match
}

void search(char* key, FILE* file_ptr) {
  char buffer[MAX_LINE];
  while (fgets(buffer, sizeof(buffer), file_ptr)) {
    if (word_match(buffer, key))
      printf("%s", buffer);
  }
}

int main(int argc, char* argv[]) {
  if (argc == 1) {
    printf("wgrep: searchterm [file ...]\n");
    exit(1);
  }

  char* key = argv[1];
  if (argc == 2) {
    // read from stdin (only key provided)
    search(key, stdin);
    return 0;
  }

  char *file_name = argv[2];
  FILE* file_ptr = fopen(file_name, "r");
  if (file_ptr == NULL) {
    printf("wgrep: cannot open file\n");
    exit(1);
  }

  search(key, file_ptr);

  return 0;
}
