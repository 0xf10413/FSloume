import pathlib

from tools import generate_config

BASIC_INI_CONFIG_FILE = """
[Master]
some_master_constant: int = 4

[Init]
some_init_constant: float = 4.

[Depends]
some_depend_variable: float = sqrt(some_init_constant + 1.)

[Headers_header]
cstddef = For size_t
climits =

[Headers_source]
cmath = For sqrt

[Override_android]
some_init_constant = sf::VideoMode::getDesktopMode().size.x
this_override_has_no_effect : int = 42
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

    static const int SOME_MASTER_CONSTANT = 4;
    static float SOME_INIT_CONSTANT;
    static float SOME_DEPEND_VARIABLE;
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
float Config::SOME_INIT_CONSTANT;
float Config::SOME_DEPEND_VARIABLE;
""".lstrip()


def test_generate_config_basic(tmp_path: pathlib.Path) -> None:
    ini_config_path = tmp_path / "config.ini"
    output_header_path = tmp_path / "ouptut.h"
    output_source_path = tmp_path / "ouptut.cpp"

    with open(ini_config_path, "w") as f:
        f.write(BASIC_INI_CONFIG_FILE)

    generate_config.write_output_files(
        ini_filename=str(ini_config_path),
        header_filename=str(output_header_path),
        source_filename=str(output_source_path),
    )

    with open(output_header_path, "r") as r:
        header_output = r.read()

    assert header_output == EXPECTED_HEADER_FILE

    with open(output_source_path, "r") as r:
        source_output = r.read()

    assert source_output == EXPECTED_CPP_FILE


# TODO: change indent to 4 spaces
# TODO: change format to toml
# TODO: change "master" parameters to constexpr
# TODO: try consteval for "init"/"depends" params
