#!/usr/bin/env python3
"""
Helper tool that transforms a resource file (e.g. a PNG) into a C source file,
as well as generates additional files to ease their import into C++ code.

This allows bundling resources into the binary directly with zero external dependency.
"""

import argparse
from glob import glob
from os.path import getsize
from pathlib import Path
from typing import TextIO

### Hardcoded settings ###

# How many bytes per C array.
# If there are more bytes, additional arrays will be created.
# Beware, the compiler may have extra requirements on the max size of a C array.
MAX_BYTES_PER_ARRAY = 4000

# How many bytes per line in the C array.
# This is purely aesthetic.
MAX_BYTES_PER_LINE = 5

# Indentation level for the C arrays and lines.
# This is purely aesthetic.
INDENT = " " * 4

### End of hardcoded settings ###


def sanitize_filename(filename: str) -> str:
    """
    Sanitizes :filename (which may contain a path) to be a valid C variable name.
    """
    return "".join(c if c.isalnum() else "_" for c in filename).lstrip("_")


def objectify(rc_folder: str, output_folder: str, max_bytes_per_array: int) -> None:
    with open(Path(output_folder) / "rc.c", "w") as w:
        w.write("#include <stddef.h> // For size_t\n\n")

        for rc_file in sorted(glob(rc_folder + "/*")):
            _objectify_file(
                rc_filename=rc_file,
                output_writer=w,
                max_bytes_per_array=max_bytes_per_array,
            )


def _objectify_file(
    rc_filename: str, output_writer: TextIO, max_bytes_per_array: int
) -> None:
    with open(rc_filename, "rb") as r:
        rc_file_data = r.read()

    base_name = sanitize_filename(rc_filename)

    number_of_arrays = len(rc_file_data) // max_bytes_per_array
    if len(rc_file_data) % max_bytes_per_array != 0:
        number_of_arrays += 1

    w = output_writer  # shorthand

    # For each chunk of the resource file...
    for i in range(number_of_arrays):
        chunk = rc_file_data[i * max_bytes_per_array : (i + 1) * max_bytes_per_array]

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
    w.write(f"const size_t {base_name}_size = {len(rc_file_data)};\n\n")


def headerify(rc_folder: str, output_folder: str, max_bytes_per_array: int) -> None:
    file = open(Path(output_folder) / "rc.h", "w")
    with file as w:
        w.write("#pragma once\n\n")
        w.write("#include <stddef.h> // For size_t\n\n")
        w.write(f"#define RC_MAX_BYTES_PER_ARRAY {max_bytes_per_array}\n\n")
        for i in sorted(glob(rc_folder + "/*")):
            size = getsize(i)
            pieces = size // max_bytes_per_array
            pieces += 1  # Add one for the null pointer at the end of the array
            if size % max_bytes_per_array != 0:
                pieces += 1  # And one more for the last incomplete array
            i = sanitize_filename(i)
            w.write(f"extern const char *{i} [{pieces}];\n")
            w.write(f"extern const size_t {i}_size;\n\n")


def cppify(rc_folder: str, output_folder: str) -> None:
    file = open(Path(output_folder) / "rc_manager.inc", "w")
    with file as w:
        first_iteration = True
        for i in sorted(glob(rc_folder + "/*")):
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
        description="Transform resource files into C arrays"
    )
    parser.add_argument("input_folder")
    parser.add_argument("output_folder")

    args = parser.parse_args()

    rc_folder = args.input_folder
    output_folder = args.output_folder

    objectify(rc_folder, output_folder, MAX_BYTES_PER_ARRAY)
    headerify(rc_folder, output_folder, MAX_BYTES_PER_ARRAY)
    cppify(rc_folder, output_folder)


if __name__ == "__main__":
    main()
