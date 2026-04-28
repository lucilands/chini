#ifndef __CHINI_H
#define __CHINI_H

typedef struct __chini chini_t;
typedef struct __chini_section chini_section_t;

chini_t *chini_parse(const char *restrict filename);
void chini_delete(chini_t *ini);

chini_section_t *chini_get_section(chini_t *ini, const char *restrict name);
char *chini_get_key(chini_section_t *section, const char *restrict name);

#ifdef CHINI_IMPLEMENTATION
#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <string.h>
#include <errno.h>
#include <ctype.h>

struct __chini_property {
	char *name;
	char *value;
};

struct __chini_section {
	const char *name;
	struct __chini_property *properties;
	unsigned int num_properties;
	unsigned int _bytes;
};

struct __chini {
	struct __chini_section *sections;
	unsigned int num_sections;
	unsigned int _bytes;
};

char *__chini_strdup(const char *s) {
    size_t len = strlen(s) + 1;
    char *p = malloc(len);
    if (p) {
        memcpy(p, s, len);
    }
    return p;
}

char *__chini_trim(char *s) {
	char *ret = __chini_strdup(s);

	int j = 0, i = 0;
	while (isspace(s[i])) i++;
	while ((ret[j++] = ret[i++]));

	return ret;
}

struct __chini_section *__chini_append_section(chini_t *ini, struct __chini_section section) {
	if (!ini->sections) {
		ini->sections = malloc(sizeof(struct __chini_section));
		ini->_bytes = sizeof(struct __chini_section);
	}
	if (ini->_bytes < sizeof(struct __chini_section) * (ini->num_sections + 1)) {
		ini->sections = realloc(ini->sections, ini->_bytes * 2);
		ini->_bytes *= 2;
	}

	//printf("INFO: Appending section %s\n", section.name);

	ini->sections[ini->num_sections++] = section;

	return &ini->sections[ini->num_sections-1];
}

char *__chini_get_name(char *line) {
	unsigned int name_len = 0;
	char *l = line+1;
	while (l[name_len] != ']' && l[name_len]) name_len++;

	char *ret = malloc(name_len+1);
	if (!ret) {errno = ENOMEM; return NULL;}
	memset(ret, 0, name_len+1);

	strncpy(ret, line+1, name_len);

	return ret;
}

void __chini_append_property(struct __chini_section *section, struct __chini_property property) {
	if (property.value == NULL || property.name == NULL) return;

	if (!section->properties) {
		section->properties = malloc(sizeof(struct __chini_property));
		section->_bytes = sizeof(struct __chini_property);
	}
	if (section->_bytes < sizeof(struct __chini_property) * (section->num_properties + 1)) {
		section->properties = realloc(section->properties, section->_bytes * 2);
		section->_bytes *= 2;
	}

	//printf("INFO: Appending property %s.%s = %s\n", section->name, property.name, property.value);

	section->properties[section->num_properties++] = property;
}

struct __chini_property __chini_parse_property(char *line) {
	struct __chini_property ret = {0};
	unsigned int name_len = 0, value_len = 0;
	char *name_start = line;
	char *l = line;

	while (l[name_len] && !isspace(l[name_len]) && l[name_len] != '=') name_len++;
	if (name_len == 0) { errno = EINVAL; return ret; }

	l += name_len;
	while (isspace(*l)) l++;
	if (*l != '=') { errno = EINVAL; return ret; }
	l++;
	while (isspace(*l) && *l != '\n') l++;

	char *value_start = l;
	while (l[value_len] && l[value_len] != '\n' && l[value_len] != ';') value_len++;
	while (value_len > 0 && isspace(value_start[value_len - 1])) value_len--;

	ret.name = malloc(name_len + 1);
	ret.value = malloc(value_len + 1);
	if (!ret.name || !ret.value) { errno = ENOMEM; exit(ENOMEM); }

	memcpy(ret.name, name_start, name_len);
	ret.name[name_len] = '\0';
	memcpy(ret.value, value_start, value_len);
	ret.value[value_len] = '\0';

	return ret;
}

chini_section_t *chini_get_section(chini_t *ini, const char *restrict name) {
	for (unsigned int i = 0; i < ini->num_sections; i++) {
		if (strcmp(ini->sections[i].name, name) == 0) return &ini->sections[i];
	}
	return NULL;
}

char *chini_get_key(chini_section_t *section, const char *restrict name) {
	for (unsigned int i = 0; i < section->num_properties; i++) {
		if (strcmp(section->properties[i].name, name) == 0) return section->properties[i].value;
	}
	return NULL;
}

chini_t *chini_parse(const char *restrict filename) {
	FILE *f = fopen(filename, "r");
	if (!f) return NULL;

	chini_t *ret = malloc(sizeof(struct __chini));
	if (!ret) {fclose(f); errno = ENOMEM; return NULL;}
	memset(ret, 0, sizeof(struct __chini));

	struct __chini_section tmp_section = {0};
	struct __chini_section *cur_section = NULL;
	char line_buf[1024];
	while (fgets(line_buf, sizeof(line_buf), f)) {
		char *line = __chini_trim(line_buf);
		if (line[0] == ';' || !line) {free(line); continue;}

		if (line[0] == '[') {
			tmp_section.name = __chini_get_name(line);
			cur_section = __chini_append_section(ret, tmp_section);
			tmp_section = (struct __chini_section) {0};
			goto end;
		}

		if (cur_section) {
			__chini_append_property(cur_section, __chini_parse_property(line));
			goto end;
		}

end:
		free(line);
	}

	fclose(f);
	return ret;
}

void chini_delete(chini_t *ini) {
	for (unsigned int i = 0; i < ini->num_sections; i++) {
		struct __chini_section section = ini->sections[i];
		for (unsigned int i = 0; i < section.num_properties; i++) {
			free(section.properties[i].name);
			free(section.properties[i].value);
		}
		free((void*)ini->sections[i].name);
		free(section.properties);
	}
	free(ini->sections);
	free(ini);
}

#endif //CHINI_IMPLEMENTATION
#endif //__CHINI_H
