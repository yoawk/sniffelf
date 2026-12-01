/**
 * parse_options.h
 * 
 */

#ifndef PARSE_OPTIONS_H
#define PARSE_OPTIONS_H

#define FLAG_ELF_HEADER (1 << 0)
#define FLAG_PROGRAM_HEADER (1 << 1)
#define FLAG_SECTIONS_HEADER (1 << 2)

typedef unsigned long long readelf_flags_t;

/* Stores the execution flags processed by the passed program options */
extern readelf_flags_t readelf_flags;

int parse_options(int argc, char *argv[]);

#endif
