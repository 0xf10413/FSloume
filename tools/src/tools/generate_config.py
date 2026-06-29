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

    class Override(BaseModel):
        platform: str
        name: str
        value: str

    master: list[Parameter] = Field(default_factory=list)
    init: list[Parameter] = Field(default_factory=list)
    depends: list[Parameter] = Field(default_factory=list)

    headers_include: list[Include] = Field(default_factory=list)
    source_include: list[Include] = Field(default_factory=list)

    override: list[Override] = Field(default_factory=list)


def variables_to_uppercase(expr: str) -> str:
    """
    Changes : width = 2*height + sin(omega)
    into : width = 2*HEIGHT + sin(OMEGA)
    """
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
        {INDENT}Config();

        """)
        )

        for param in config.master:
            w.write(
                f"{INDENT}static constexpr {param.type} {param.NAME} = {param.value};\n"
            )

        for param in it.chain(config.init, config.depends):
            w.write(f"{INDENT}static constinit {param.type} {param.NAME};\n")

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

        w.write("\nConfig::Config()\n{\n")
        for param in config.init:
            for override in config.override:
                if override.name == param.name:
                    w.write(f"#if defined(F_CONFIG_{override.platform.upper()})\n")
                    w.write(f"{INDENT}{param.NAME} = {override.value};\n")
                    w.write("#else\n")
                    w.write(f"{INDENT}{param.NAME} = {param.VALUE};\n")
                    w.write("#endif\n")
                    break
            else:
                w.write(f"{INDENT}{param.NAME} = {param.VALUE};\n")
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
