/******************************************************************************************************************************************
 *                                                                                                                                        *
 * generate_unicode_case_folding_table - Tool for generating a C++ header containing a Unicode case folding table.                        *
 *                                                                                                                                        *
 * Usage: generate_unicode_case_folding_table INPUT OUTPUT NAME                                                                           *
 *  - INPUT: path to CaseFolding.txt                                                                                                      *
 *  - OUTPUT: output file path                                                                                                            *
 *  - NAME: C++ array variable name                                                                                                       *
 *                                                                                                                                        *
 ******************************************************************************************************************************************/

#include <ctype.h>
#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Case folding key-value pair. */
typedef struct key_value_t
{
	/* Case folding key. */
	uint32_t key;

	/* Case folding value (may be 1-3 codepoints long). */
	uint32_t case_folded[3];
} key_value_t;

/* Case folding key-value pair vector. */
typedef struct key_value_vector_t
{
	/* Pointer to the data of the vector. */
	key_value_t* data;

	/* Size of the vector. */
	size_t size;

	/* Capacity of the vector. */
	size_t capacity;
} key_value_vector_t;

/* Signals the program to continue executing. */
#define CONTINUE -1

//

/* Validates the command-line arguments passed to embed_cpp_string. */
int validate_command_line_args(int argc, char* argv[])
{
	const char* it;

	if (argc != 4) {
		int exit_code;

		exit_code = !(argc <= 1 || strcmp(argv[1], "help") || strcmp(argv[1], "--help"));
		fprintf(exit_code == 0 ? stdout : stderr,
				"Usage: %s INPUT OUTPUT NAME\n"
				"Generate a C++ header containing the Unicode case folding table.\n",
				argc > 0 ? argv[0] : "generate_unicode_case_folding_table");
		return exit_code;
	}
	for (it = argv[3]; *it != '\0'; ++it) {
		if (*it != '_' && (!isalnum(*it) || (it == argv[3] && isdigit(*it)))) {
			fprintf(stderr, "generate_unicode_case_folding_table: error: Invalid variable name '%s'", argv[3]);
			return 1;
		}
	}

	return CONTINUE;
}

/* Opens the input and output files. */
int open_files(const char* input_path, FILE** input, const char* output_path, FILE** output)
{
	*input = fopen(input_path, "r");
	if (!*input) {
		fprintf(stderr, "generate_unicode_case_folding_table: %s: %s", input_path, strerror(errno));
		return 1;
	}
	*output = fopen(output_path, "w");
	if (!*output) {
		fprintf(stderr, "generate_unicode_case_folding_table: %s: %s", output_path, strerror(errno));
		fclose(*input);
		return 1;
	}

	return CONTINUE;
}

/* Parses the input into a key-value pair vector. */
int parse_input(const char* input_path, FILE* input, key_value_vector_t* output)
{
	char buffer[256];

	while (fgets(buffer, 256, input)) {
		unsigned int key;
		char type;
		char case_folded_buffer[16];
		unsigned int case_folded[3] = {0};
		key_value_t* pair;
		char* cursor;
		char* end;
		int i;

		if (buffer[0] == '\0' || buffer[0] == '\n' || buffer[0] == '#') {
			continue;
		}

		if (sscanf(buffer, "%x; %c; %15[^;]", &key, &type, case_folded_buffer) != 3) {
			fprintf(stderr, "generate_unicode_case_folding_table: %s: Error while parsing file", input_path);
			return 1;
		}

		if (type != 'C' && type != 'F') {
			continue;
		}

		cursor = case_folded_buffer;
		for (i = 0; i < 3; ++i) {
			unsigned long cp;

			while (isspace((unsigned char)*cursor)) {
				++cursor;
			}
			if (*cursor == '\0') {
				break;
			}

			errno = 0;
			cp = strtoul(cursor, &end, 16);
			if (errno != 0 || end == cursor || cp > 0x10ffff) {
				fprintf(stderr, "generate_unicode_case_folding_table: %s: Error while parsing file", input_path);
				return 1;
			}

			case_folded[i] = cp;
			cursor = end;
		}

		while (isspace((unsigned char)*cursor)) {
			++cursor;
		}
		if (*cursor != '\0') {
			fprintf(stderr, "generate_unicode_case_folding_table: %s: Error while parsing file", input_path);
			return 1;
		}

		if (!output->data || output->size == output->capacity) {
			size_t old_capacity = output->capacity;
			key_value_t* new_data;

			output->capacity = output->capacity > 0 ? output->capacity * 2 : 16;
			new_data = realloc(output->data, output->capacity * sizeof(key_value_t));
			if (!new_data) {
				fprintf(stderr, "generate_unicode_case_folding_table: %s: Error while parsing file", input_path);
				return 1;
			}
			else {
				output->data = new_data;
			}

			memset(new_data + old_capacity, 0, (output->capacity - old_capacity) * sizeof(key_value_t));
		}

		pair = &output->data[output->size];
		pair->key = key;
		for (i = 0; i < 3 && case_folded[i] != 0; ++i) {
			pair->case_folded[i] = case_folded[i];
		}
		++output->size;
	}

	if (ferror(input)) {
		fprintf(stderr, "generate_unicode_case_folding_table: %s: Error while reading file", input_path);
		return 1;
	}

	return CONTINUE;
}

/* Writes the key-value pair vector to the output file. */
int write_to_output(const key_value_vector_t* key_values, const char* output_path, FILE* output, const char* name)
{
	size_t i;
	int j;

	if (fprintf(output, "#pragma once\n"
						"#include <tr/utility/integer.hpp>\n\n"
						"namespace tr::internal {\n") < 0) {
		fprintf(stderr, "generate_unicode_case_folding_table: %s: Error while writing file", output_path);
		return 1;
	}

	if (fprintf(output, "\tstruct case_folding_table_entry {\n"
						"\t\t/// @brief Value being case-folded.\n"
						"\t\tu32 key;\n"
						"\n"
						"\t\t/// @brief Equivalent case-folded value.\n"
						"\t\tstd::array<u32, 3> case_folded;\n"
						"\t};\n\n") < 0) {
		fprintf(stderr, "generate_unicode_case_folding_table: %s: Error while writing file", output_path);
		return 1;
	}

	if (fprintf(output, "\tconstexpr case_folding_table_entry %s[] {\n", name) < 0) {
		fprintf(stderr, "generate_unicode_case_folding_table: %s: Error while writing file", output_path);
		return 1;
	}

	for (i = 0; i < key_values->size; ++i) {
		if (fprintf(output, "\t\t{0x%x, {", key_values->data[i].key) < 0) {
			fprintf(stderr, "generate_unicode_case_folding_table: %s: Error while writing file", output_path);
			return 1;
		}

		for (j = 0; j < 3 && key_values->data[i].case_folded[j] != 0; ++j) {
			if (fprintf(output, "0x%x, ", key_values->data[i].case_folded[j]) < 0) {
				fprintf(stderr, "generate_unicode_case_folding_table: %s: Error while writing file", output_path);
				return 1;
			}
		}

		if (fprintf(output, "}},\n") < 0) {
			fprintf(stderr, "generate_unicode_case_folding_table: %s: Error while writing file", output_path);
			return 1;
		}
	}

	if (fprintf(output, "\t};\n}\n") < 0) {
		fprintf(stderr, "generate_unicode_case_folding_table: %s: Error while writing file", output_path);
		return 1;
	}

	return EXIT_SUCCESS;
}

int main(int argc, char* argv[])
{
	int result;
	FILE* input;
	FILE* output;

	result = validate_command_line_args(argc, argv);
	if (result != CONTINUE) {
		return result;
	}

	result = open_files(argv[1], &input, argv[2], &output);
	if (result != CONTINUE) {
		return result;
	}

	key_value_vector_t key_values = {NULL, 0, 0};
	result = parse_input(argv[1], input, &key_values);
	fclose(input);
	if (result != CONTINUE) {
		free(key_values.data);
		fclose(output);
		return result;
	}

	result = write_to_output(&key_values, argv[2], output, argv[3]);
	free(key_values.data);
	fclose(output);
	return result;
}