#!/usr/bin/env python3
"""
Helper tool that transforms a resource file (e.g. a PNG) into a C source file,
as well as generates additional files to ease their import into C++ code.

This allows bundling resources into the binary directly with zero external dependency.
"""

import argparse
from glob import iglob
from os.path import getsize

### Hardcoded settings ###

# How many bytes per C array.
# If there are more bytes, additional arrays will be created.
# Beware, the compiler may have extra requirements on the max size of a C array.
MAX_BYTES_PER_ARRAY = 4000

# How many bytes per line in the C array.
# This is purely aestetic.
MAX_BYTES_PER_LINE = 5

# Indentation level for the C arrays and lines.
# This is purely aestetic.
INDENT = " " * 4

### End of hardcoded settings ###


def sanitize_filename(filename: str) -> str:
    """
    Sanitizes :filename (which may contain a path) to be a valid C variable name.
    """
    return "".join(c if c.isalnum() else "_" for c in filename).lstrip("_")


def objectify(rc_filename: str, output_file: str, max_bytes_per_array: int) -> None:
    with open(rc_filename, "rb") as r:
        rc_file_data = r.read()

    base_name = sanitize_filename(rc_filename)

    number_of_arrays = len(rc_file_data) // max_bytes_per_array
    if len(rc_file_data) % max_bytes_per_array != 0:
        number_of_arrays += 1

    with open(output_file, "w") as w:
        w.write("#include <stddef.h> // For size_t\n\n")

        # For each chunk of the resource file...
        for i in range(number_of_arrays):
            chunk = rc_file_data[
                i * max_bytes_per_array : (i + 1) * max_bytes_per_array
            ]

            w.write(f"const char {base_name}_{i} [] =\n")

            # For each sub-chunk of the chunk, write a line of hexified bytes
            number_of_lines = len(chunk) // MAX_BYTES_PER_LINE
            if len(chunk) % MAX_BYTES_PER_LINE != 0:
                number_of_lines += 1
            for j in range(number_of_lines):
                sub_chunk = chunk[j * MAX_BYTES_PER_LINE : (j + 1) * MAX_BYTES_PER_LINE]
                hexified_sub_chunk = "".join(f"\\x{b:02x}" for b in sub_chunk)
                w.write(f'{INDENT}"{hexified_sub_chunk}"\n')

            w.write(";\n\n")

        # Write the array of arrays...
        w.write(f"const char *{base_name} [{number_of_arrays + 1}] = {{\n")
        for i in range(0, number_of_arrays):
            w.write(f"{INDENT}{base_name}_{i},\n")
        w.write(f"{INDENT}0,\n")
        w.write("};\n\n")

        # ... and the total size
        w.write(f"const size_t {base_name}_size = {len(rc_file_data)};\n")


def headerify(rc_filename: str, output_file: str, max_bytes_per_array: int) -> None:
    file = open(output_file, "w")
    with file as w:
        w.write("#pragma once\n\n")
        w.write("#include <stddef.h> // For size_t\n\n")
        w.write(f"#define RC_MAX_BYTES_PER_ARRAY {max_bytes_per_array}\n\n")
        for i in iglob(rc_filename + "/*"):
            size = getsize(i)
            pieces = size // max_bytes_per_array
            pieces += 1  # Add one for the null pointer at the end of the array
            if size % max_bytes_per_array != 0:
                pieces += 1  # And one more for the last incomplete array
            i = sanitize_filename(i)
            w.write(f"extern const char *{i} [{pieces}];\n")
            w.write(f"extern const size_t {i}_size;\n\n")


def cppify(rc_folder: str, output_file: str) -> None:
    file = open(output_file, "w")
    with file as w:
        first_iteration = True
        for i in iglob(rc_folder + "/*"):
            i = sanitize_filename(i)
            if first_iteration:
                w.write("if ")
                first_iteration = False
            else:
                w.write("else if ")
            w.write(f'(name == "{i}")\n')
            w.write(f"{INDENT}return ResourceStream({i}, {i}_size);\n")


def main() -> None:
    parser = argparse.ArgumentParser(
        description="Transform ressource files into C arrays"
    )
    parser.add_argument(
        "mode",
        choices=["rc2c", "rc2h", "rc2cpp"],
        help="rc2c : resource file to C file, "
        " rc2h : resource folder to C header"
        " rc2cpp : ressource folder to C++ ressource manager source",
    )
    parser.add_argument("input")
    parser.add_argument("output")

    args = parser.parse_args()

    rc_folder_or_filename = args.input
    output_file = args.output

    if args.mode == "rc2c":
        objectify(rc_folder_or_filename, output_file, MAX_BYTES_PER_ARRAY)
    elif args.mode == "rc2h":
        headerify(rc_folder_or_filename, output_file, MAX_BYTES_PER_ARRAY)
    elif args.mode == "rc2cpp":
        cppify(rc_folder_or_filename, output_file)


if __name__ == "__main__":
    main()
