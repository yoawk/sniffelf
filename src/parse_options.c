/**
 * parse_options.c
 * Handles the parsing of command line execution options
 */

#include "parse_options.h"

#include <argp.h>

static error_t parse_opt(int key, char *arg, struct argp_state *state);

static const struct argp_option options[] = {
    {"all", 'a', NULL, 0, "Display all information", 0},
    {"header", 'h', NULL, 0, "Display the ELF header", 0},
    {"program-headers", 'l', NULL, 0, "Display the program (segment) headers", 0},
    {"section-headers", 'S', NULL, 0, "Display the sections' headers", 0},
    {"all-headers", 'H', NULL, 0, "Display the: ELF header, program headers, and section headers", 0},
    {NULL, 0, NULL, 0, NULL, 0}
};

static const struct argp argp = {
    .options = options,
    .parser = parse_opt,
    .args_doc = "ELF file(s)",
    .doc = "A mini readelf clone for inspecting ELF formatted files"
};

readelf_flags_t readelf_flags;

int parse_options(int argc, char *argv[]) {
    argp_program_version = "sniffelf version 1.0";


    int arg_index;
    argp_parse(&argp, argc, argv, 0, &arg_index, NULL);

    return 0;
}

static error_t parse_opt(int key, char *arg __attribute__((unused)), struct argp_state *state __attribute__((unused))) {
        switch (key) {
            case 'a':
                readelf_flags |= FLAG_ELF_HEADER;
                readelf_flags |= FLAG_PROGRAM_HEADER;
                readelf_flags |= FLAG_SECTIONS_HEADER;
                break;

            case 'h':
                readelf_flags |= FLAG_ELF_HEADER;
                break;

            case 'l':
                readelf_flags |= FLAG_PROGRAM_HEADER;
                break;

            case 'S':
                readelf_flags |= FLAG_SECTIONS_HEADER;
                break;

            case 'H':
                readelf_flags |= FLAG_ELF_HEADER;
                readelf_flags |= FLAG_PROGRAM_HEADER;
                readelf_flags |= FLAG_SECTIONS_HEADER;
                break;

            default:
                return ARGP_ERR_UNKNOWN;
        }
        return 0;
    }
