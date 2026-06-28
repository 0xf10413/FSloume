#!/usr/bin/env python3
"""
Parses a .ini files that helps generate C++ constants.
Those constants come in three flavors:
- "Master" constants are actual constant expressions
- "Init" constants are constant, but need to be computed at runtime once
- "Depends" constant are like "Init" constants, but may depend on other constants,
  including other "Depends" ones

Additionally, extra #includes can be specified for the generated files.

Finally, configuration can be tweaked depending on the actual compilation target.
"""

import argparse
import configparser
import re
from sys import stdout


class ConfigHeader(object):
    def __init__(self, header: str, cg: configparser.ConfigParser):
        self.cg = cg
        self.file = stdout if header == "-" else open(header, "w")
        self.file.write("#pragma once\n\n")

        self.write_headers()

        self.file.write("class Config\n{\n")
        self.file.write("private:\n")
        self.file.write("   void updateParams();\n")
        self.file.write("public:\n")
        self.file.write("   Config();\n\n")

    def parse(self) -> None:
        for sec in ["Master", "Init", "Depends"]:
            cur_sec = self.cg[sec]
            for var in cur_sec:
                type, expr = explode_expr(cur_sec[var])
                self.add_variable(sec, var.upper(), type, expr)
        self.conclude()

    def add_variable(self, kind: str, name: str, type: str, expr: str) -> None:
        """
        - kind : master, init, depends
        - name : nom de la variable
        - type : type C de la variable
        - expr : expression de définition
        NB: pas besoin de prendre en compte les override ici
        """
        if kind == "Master":
            self.file.write(
                "   static const {type} {name} = {expr};\n".format(
                    name=name, type=type, expr=expr
                )
            )
        elif kind == "Init" or kind == "Depends":
            self.file.write("   static {type} {name};\n".format(name=name, type=type))
        else:
            raise RuntimeError("Unknown kind {}".format(kind))

    def write_headers(self) -> None:
        sec = self.cg["Headers_header"]
        for h in sec:
            reason = sec[h]
            self.file.write("#include <{}>".format(h))
            if reason:
                self.file.write(" // {}".format(reason))
            self.file.write("\n")
        self.file.write("\n")

    def conclude(self) -> None:
        self.file.write("};\n\n")
        self.file.write("typedef Config CG;\n")
        if self.file is not stdout:
            self.file.close()


class ConfigSource(object):
    def __init__(self, source: str, ini: configparser.ConfigParser) -> None:
        self.cg = ini
        self.platforms = [
            sec.split("_")[1] for sec in self.cg.sections() if "Override_" in sec
        ]
        self.file = stdout if source == "-" else open(source, "w")
        self.file.write('#include "config.h"\n')

    def parse(self) -> None:
        self.write_headers()
        self.write_ctor()
        self.write_update_params()
        self.write_definitions()

    def write_headers(self) -> None:
        sec = self.cg["Headers_source"]
        for h in sec:
            reason = sec[h]
            self.file.write("#include <{}>".format(h))
            if reason:
                self.file.write(" // {}".format(reason))
            self.file.write("\n")
        self.file.write("\n")

    def write_ctor(self) -> None:
        self.file.write("Config::Config()\n{\n")
        cur_sec = self.cg["Init"]
        for var in cur_sec:
            overrides = [o for o in self.platforms if var in self.cg["Override_" + o]]
            if not overrides:
                self.add_variable(cur_sec, var)
            else:
                self.add_variable_ctor_override(var, overrides)
        self.file.write("   updateParams();\n")
        self.file.write("}\n\n")

    def write_update_params(self) -> None:
        self.file.write("void Config::updateParams()\n{\n")
        cur_sec = self.cg["Depends"]
        for var in cur_sec:
            self.add_variable(cur_sec, var, capitalize=True)
        self.file.write("}\n\n")

    def write_definitions(self) -> None:
        for sec in ["Master", "Init", "Depends"]:
            for var in self.cg[sec]:
                type, expr = explode_expr(self.cg[sec][var])
                var = var.upper()
                if sec == "Master":
                    self.file.write(
                        "const {type} Config::{name};\n".format(type=type, name=var)
                    )
                else:
                    self.file.write(
                        "{type} Config::{name};\n".format(type=type, name=var)
                    )

    def add_variable(
        self, section: configparser.SectionProxy, var: str, capitalize: bool = False
    ) -> None:
        if "=" in section[var]:
            type, expr = explode_expr(section[var])
            expr = self.capitalize(expr)
            var = var.upper()
            self.file.write("   {name} = {expr};\n".format(name=var, expr=expr))
        else:  # nom = expr
            expr = section[var]
            self.file.write("   {name} = {expr};\n".format(name=var.upper(), expr=expr))

    def capitalize(self, expr: str) -> str:
        """
        Transforme : width = 2*height + omega
        en : width = 2*HEIGHT + OMEGA
        """
        expr = expr.upper()
        # Garde les noms de fonction en minuscules
        expr = re.sub(r"([A-Z_]+) *\(", lambda x: x.group(0).lower(), expr)
        return expr

    def add_variable_ctor_override(self, var: str, overrides: list[str]) -> None:
        self.file.write("  #if defined(F_CONFIG_{})\n".format(overrides[0].upper()))
        self.add_variable(self.cg["Override_{}".format(overrides[0])], var)
        for o in overrides[1:]:
            self.file.write("  #elif defined(F_CONFIG_{})\n".format(o.upper()))
            self.add_variable(self.cg["Override_{}".format(o)], var)
        self.file.write("  #else\n")
        self.add_variable(self.cg["Init"], var)
        self.file.write("  #endif\n\n")


def explode_expr(expr: str) -> tuple[str, str]:
    """
    Convertit une expression de la forme 'type = expr' en (type, expr)
    """
    type, expr = expr.split(" = ")
    return (type.strip(), expr.strip())


def write_output_files(
    *, ini_filename: str, header_filename: str, source_filename: str
) -> None:
    cg = configparser.ConfigParser()
    cg.optionxform = str  # type: ignore
    cg.read(ini_filename)
    header = ConfigHeader(header_filename, cg)
    header.parse()
    source = ConfigSource(source_filename, cg)
    source.parse()


def main() -> None:
    parser = argparse.ArgumentParser(
        description="Write some constants that can be initialized"
    )
    parser.add_argument("input_ini", help="INI file with all constants")
    parser.add_argument("output_h", help="Header output")
    parser.add_argument("output_cpp", help="Source output")

    args = parser.parse_args()

    ini_filename = args.input_ini
    header_filename = args.output_h
    source_filename = args.output_cpp

    write_output_files(
        ini_filename=ini_filename,
        header_filename=header_filename,
        source_filename=source_filename,
    )


if __name__ == "__main__":
    main()
