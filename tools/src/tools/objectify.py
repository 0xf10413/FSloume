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


class CString:
    """
    Une lignes de bytes C-isée
    """

    def __init__(self, master: "CResource") -> None:
        self.master = master
        self.opened = False

    def begin(self) -> None:
        if self.opened:
            return
        self.master.file.write(INDENT + '"')
        self.opened = True

    def end(self) -> None:
        if not self.opened:
            return
        self.master.file.write('"\n')
        self.opened = False


class CArray:
    """
    Une variable C, aggrégat de CLinestring
    """

    def __init__(self, master: "CResource") -> None:
        self.master = master
        self.opened = False

    def begin(self) -> None:
        if self.opened:
            return
        self.master.file.write(
            "const char {}_{} [] =\n".format(
                self.master.rc_var_name,
                self.master.index_of_cur_array,
            )
        )
        self.opened = True

    def end(self) -> None:
        if not self.opened:
            return
        self.master.file.write(";\n\n")
        self.opened = False


class CResource:
    """
    Une ressource C-isée
    """

    def __init__(
        self, c_filename: str, rc_filename: str, max_bytes_per_array: int
    ) -> None:
        self.file = open(c_filename, "w")
        self.total_size = getsize(rc_filename)
        self.max_bytes_per_array = max_bytes_per_array
        self.rc_var_name = (
            rc_filename.replace(".", "_").replace("/", "_").replace("-", "_")
        )
        self.bytes_in_cur_line = 0
        self.bytes_in_cur_array = 0
        self.index_of_cur_array = 0
        self.file.write("#include <stddef.h> // For size_t\n\n")
        self.cstr = CString(self)
        self.carray = CArray(self)
        self.carray.begin()
        self.cstr.begin()

    def add(self, byte: int) -> None:
        # Premier test : si le tableau est plein, on passe au suivant
        if self.bytes_in_cur_array == self.max_bytes_per_array:
            self.cstr.end()
            self.carray.end()

            self.bytes_in_cur_line = 0
            self.bytes_in_cur_array = 0
            self.index_of_cur_array += 1

            self.carray.begin()
            self.cstr.begin()
        # Deuxième test : si la ligne est pleine, on passe à la suivante
        elif self.bytes_in_cur_line == MAX_BYTES_PER_LINE:
            self.cstr.end()
            self.bytes_in_cur_line = 0
            self.cstr.begin()
        # On peut insérer en toute sérénité
        self.file.write("{0:#04x}".format(byte).replace("0", "\\", 1))
        self.bytes_in_cur_line += 1
        self.bytes_in_cur_array += 1

    def _conclude(self) -> None:
        """
        Achève le fichier en insérant un tableau des tableaux
        puis en notant la taille totale
        """
        self.cstr.end()
        self.carray.end()
        self.file.write(
            "const char *{} [{}] = {}\n".format(
                self.rc_var_name, self.index_of_cur_array + 2, "{"
            )
        )
        for i in range(self.index_of_cur_array + 1):
            self.file.write(
                "{}{}_{},\n".format(
                    INDENT,
                    self.rc_var_name,
                    i,
                )
            )
        self.file.write(
            "{}0,\n".format(
                INDENT,
            )
        )
        self.file.write("};\n\n")
        self.file.write(
            "const size_t {} = {};\n".format(
                self.rc_var_name + "_size", self.total_size
            )
        )

    def __enter__(self) -> "CResource":
        """
        Appelée à l'entrée d'un contexte
        Aucun traitement spécifique à effectuer
        """
        return self

    def __exit__(self, type: type, value: object, traceback: object) -> None:
        """
        Appelée à la sortie d'un contexte
        S'assure que le fichier est correctement conclu et fermé
        """
        self._conclude()
        self.file.close()


def objectify(rc_filename: str, output_file: str, max_bytes_per_array: int) -> None:
    with (
        open(rc_filename, "rb") as r,
        CResource(output_file, rc_filename, max_bytes_per_array) as w,
    ):
        for byteline in r:
            for byte in byteline:
                w.add(byte)


def headerify(rc_filename: str, output_file: str, max_bytes_per_array: int) -> None:
    file = open(output_file, "w")
    with file as w:
        w.write("#pragma once\n\n")
        w.write("#include <stddef.h> // For size_t\n\n")
        w.write("#define RC_MAX_BYTES_PER_ARRAY {}\n\n".format(max_bytes_per_array))
        for i in iglob(rc_filename + "/*"):
            size = getsize(i)
            pieces = size // max_bytes_per_array + 2
            i = i.replace(".", "_").replace("/", "_").replace("-", "_")
            w.write("extern const char *{} [{}];\n".format(i, pieces))
            w.write("extern const size_t {};\n\n".format(i + "_size"))


def cppify(rc_folder: str, output_file: str) -> None:
    file = open(output_file, "w")
    with file as w:
        first_iteration = True
        for i in iglob(rc_folder + "/*"):
            i = i.replace(".", "_").replace("/", "_").replace("-", "_")
            if first_iteration:
                w.write("if ")
                first_iteration = False
            else:
                w.write("else if ")
            w.write('(name == "{}")\n'.format(i))
            w.write("   return ResourceStream({}, {}_size);\n".format(i, i))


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
