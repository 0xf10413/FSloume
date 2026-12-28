#!/usr/bin/env python3
"""
Parses a .ini files that helps generate C++ parameters.
Those parameters come in three flavors:
- "Master" params are actual constant expressions
- "Init" params are chosen at runtime: they are the arguments of the constructor, and their values are the defaults
- "Depends" are constant too, but are computed in a second phase, after init params.

"Depends" params may be defined from any previously declared param, "init" params only from master ones.

Additionally, extra #includes can be specified for the generated files (both header and source).
"""

import argparse
import itertools as it
import re
import tomllib
from textwrap import dedent
from typing import Optional

from pydantic import BaseModel, Field, computed_field

INDENT = " " * 4


class Config(BaseModel):
    class Parameter(BaseModel):
        name: str
        type: str
        value: str
        comment: str

        @computed_field  # type: ignore[prop-decorator]
        @property
        def NAME(self) -> str:
            return self.name.upper()

        @computed_field  # type: ignore[prop-decorator]
        @property
        def VALUE(self) -> str:
            return variables_to_uppercase(self.value)

    class Include(BaseModel):
        name: str
        comment: Optional[str] = None

    master: list[Parameter] = Field(default_factory=list)
    init: list[Parameter] = Field(default_factory=list)
    depends: list[Parameter] = Field(default_factory=list)

    headers_include: list[Include] = Field(default_factory=list)
    source_include: list[Include] = Field(default_factory=list)


def variables_to_uppercase(expr: str) -> str:
    """
    Changes : 2*height + sin(omega)
    into : 2*HEIGHT + sin(OMEGA)
    """
    # Put everything in uppercase
    expr = expr.upper()
    # Then convert all function calls to lowercase
    expr = re.sub(r"([A-Z_]+) *\(", lambda x: x.group(0).lower(), expr)
    return expr


def read_config_and_write_output(
    *, toml_filename: str, header_filename: str, source_filename: str
) -> None:
    # Read config
    with open(toml_filename, "rb") as r:
        config = Config(**tomllib.load(r))

    init_args = ", ".join(
        f"{param.type} {param.name} = {param.VALUE}" for param in config.init
    )

    # Write header file
    with open(header_filename, "w") as w:
        w.write("#pragma once\n\n")

        for header in config.headers_include:
            w.write(f"#include <{header.name}>")
            if header.comment:
                w.write(f" // {header.comment}")
            w.write("\n")

        w.write(
            dedent(f"""
        class Config
        {{
        private:
        {INDENT}void updateParams();
        public:
        {INDENT}Config({init_args});

        """)
        )

        for param in config.master:
            w.write(f"{INDENT}// {param.comment}\n")
            w.write(
                f"{INDENT}static constexpr {param.type} {param.NAME} = {param.value};\n\n"
            )

        for param in it.chain(config.init, config.depends):
            w.write(f"{INDENT}// {param.comment}\n")
            w.write(f"{INDENT}static constinit {param.type} {param.NAME};\n\n")

        w.write("};\n\n")
        w.write("typedef Config CG;\n")

    # Write source file
    with open(source_filename, "w") as w:
        w.write('#include "config.h"\n')

        for header in config.source_include:
            w.write(f"#include <{header.name}>")
            if header.comment:
                w.write(f" // {header.comment}")
            w.write("\n")

        init_params = ", ".join(f"{param.type} {param.name}" for param in config.init)
        w.write(f"\nConfig::Config({init_params})\n{{\n")
        for param in config.init:
            w.write(f"{INDENT}{param.NAME} = {param.name};\n")
        w.write(f"\n{INDENT}updateParams();\n")
        w.write("}\n\n")

        w.write("void Config::updateParams()\n{\n")
        for param in config.depends:
            w.write(f"{INDENT}{param.NAME} = {param.VALUE};\n")
        w.write("}\n\n")

        for param in config.master:
            w.write(f"const {param.type} Config::{param.NAME};\n")
        for param in it.chain(config.init, config.depends):
            w.write(f"constinit {param.type} Config::{param.NAME};\n")


def main() -> None:
    parser = argparse.ArgumentParser(
        description="Write some params that can be initialized via each other"
    )
    parser.add_argument("toml_filename", help="TOML file with all params")
    parser.add_argument("output_h", help="Header output")
    parser.add_argument("output_cpp", help="Source output")

    args = parser.parse_args()

    toml_filename = args.toml_filename
    header_filename = args.output_h
    source_filename = args.output_cpp

    read_config_and_write_output(
        toml_filename=toml_filename,
        header_filename=header_filename,
        source_filename=source_filename,
    )


if __name__ == "__main__":
    main()
