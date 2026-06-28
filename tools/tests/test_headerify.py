import pathlib
from textwrap import dedent

from tools import objectify


def test_headerify_basic(tmp_path: pathlib.Path) -> None:
    # Create a dummy resource folder with somme dummy resources
    resource_folder = tmp_path / "resources"
    resource_folder.mkdir()

    (resource_folder / "file1.txt").touch()
    (resource_folder / "file2.txt").touch()

    objectify.headerify(str(resource_folder), str(tmp_path / "basic_resource.h"), 10)

    with open(tmp_path / "basic_resource.h", "r") as f:
        content = f.read()

    resource_folder_sanitized = objectify.sanitize_filename(str(resource_folder))

    assert (
        content
        == dedent(f"""
        #pragma once
        
        #include <stddef.h> // For size_t
        
        #define RC_MAX_BYTES_PER_ARRAY 10
        
        extern const char *_{resource_folder_sanitized}_file2_txt [2];
        extern const size_t _{resource_folder_sanitized}_file2_txt_size;
        
        extern const char *_{resource_folder_sanitized}_file1_txt [2];
        extern const size_t _{resource_folder_sanitized}_file1_txt_size;
    """).strip()
        + "\n\n"
    )

    # TODO: there shouldn't be a leading underscore
