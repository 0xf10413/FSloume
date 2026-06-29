import pathlib

from tools import generate_config

BASIC_TOML_CONFIG_FILE = """
[[master]]
# Master params are constexpr
name = "some_master_constant"
type = "int"
value = "4"
comment = "A very important constant"

[[init]]
# Init params may only depend on master params and previously declared init params
name = "some_init_constant"
type = "float"
value = "4."
comment = "A very important init parameter"

[[depends]]
# Depends params may depend on both master, init params and other depends params
# The order of definition matters
name = "some_depend_variable"
type = "float"
value = "sqrt(some_init_constant + 1.)"
comment = "A very important parameter"

[[headers_include]]
name = "cstddef"
comment = "For size_t"

[[headers_include]]
name = "climits"

[[source_include]]
name = "cmath"
comment = "For sqrt"

[[override]]
# For now, overrides may only apply to init params
platform = "android"
name = "some_init_constant"
value = "sf::VideoMode::getDesktopMode().size.x"

[[override]]
# Overrides do not have to match an existing variable
platform = "android"
name = "this_override_has_no_effect"
value = "42"
"""

EXPECTED_HEADER_FILE = """
#pragma once

#include <cstddef> // For size_t
#include <climits>

class Config
{
private:
    void updateParams();
public:
    Config();

    // A very important constant
    static constexpr int SOME_MASTER_CONSTANT = 4;

    // A very important init parameter
    static constinit float SOME_INIT_CONSTANT;

    // A very important parameter
    static constinit float SOME_DEPEND_VARIABLE;

};

typedef Config CG;
""".lstrip()

EXPECTED_CPP_FILE = """
#include "config.h"
#include <cmath> // For sqrt

Config::Config()
{
#if defined(F_CONFIG_ANDROID)
    SOME_INIT_CONSTANT = sf::VideoMode::getDesktopMode().size.x;
#else
    SOME_INIT_CONSTANT = 4.;
#endif

    updateParams();
}

void Config::updateParams()
{
    SOME_DEPEND_VARIABLE = sqrt(SOME_INIT_CONSTANT + 1.);
}

const int Config::SOME_MASTER_CONSTANT;
constinit float Config::SOME_INIT_CONSTANT;
constinit float Config::SOME_DEPEND_VARIABLE;
""".lstrip()


def test_generate_config(tmp_path: pathlib.Path) -> None:
    ini_config_path = tmp_path / "config.toml"
    output_header_path = tmp_path / "ouptut.h"
    output_source_path = tmp_path / "ouptut.cpp"

    with open(ini_config_path, "w") as f:
        f.write(BASIC_TOML_CONFIG_FILE)

    generate_config.read_config_and_write_output(
        toml_filename=str(ini_config_path),
        header_filename=str(output_header_path),
        source_filename=str(output_source_path),
    )

    with open(output_header_path, "r") as r:
        header_output = r.read()

    assert header_output == EXPECTED_HEADER_FILE

    with open(output_source_path, "r") as r:
        source_output = r.read()

    assert source_output == EXPECTED_CPP_FILE
