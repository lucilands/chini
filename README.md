# Chini - A INI parser

Chini is a header-only stb-style ini parsing library. It's mostly based on the spec provided by [Wikipedia (https://en.wikipedia.org/wiki/INI_file)]

## Usage

### Basic example
main.c
```C
#define CHINI_IMPLEMENTATION
#include <chini.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>


int main() {
    chini_t *ini = chini_parse("example.ini");
    if (ini == NULL) {
        printf("ERROR: Failed to parse \"example.ini\": %s\n", strerror(errno));
    }
    
    chini_section_t *user = chini_get_section(ini, "user");
    printf("Logging in with user: %s\n", chini_get_key(user, "username"));

    chini_delete(ini);
}
```

example.ini
```ini
[user]
name = John Doe
username = doejo
profile_picture = pfps/doejo.jpg
```
