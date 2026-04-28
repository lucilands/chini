#define CHINI_IMPLEMENTATION
#include "chini.h"

#include <string.h>
#include <errno.h>
#include <stdio.h>



int main(void) {
	chini_t *options = chini_parse("test.ini");
	if (!options) {
		printf("ERROR: Failed to parse ini: %s\n", strerror(errno));
		return 1;
	}

	chini_section_t *database = chini_get_section(options, "database");
	printf("Connecting to: %s:%s\n", chini_get_key(database, "server"), chini_get_key(database, "port"));

	chini_delete(options);
	return 0;
}
