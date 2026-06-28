import pathlib
from textwrap import dedent

from tools import objectify


def test_cppify_basic(tmp_path: pathlib.Path) -> None:
    # Create a dummy resource folder with somme dummy resources
    resource_folder = tmp_path / "resources"
    resource_folder.mkdir()

    (resource_folder / "file1.txt").touch()
    (resource_folder / "file2.txt").touch()

    objectify.cppify(str(resource_folder), str(tmp_path / "basic_resource.cpp"))

    with open(tmp_path / "basic_resource.cpp", "r") as f:
        content = f.read()

    resource_folder_sanitized = objectify.sanitize_filename(str(resource_folder))

    assert (
        content
        == dedent(f"""
            if (name == "_{resource_folder_sanitized}_file2_txt")
               return ResourceStream(_{resource_folder_sanitized}_file2_txt, _{resource_folder_sanitized}_file2_txt_size);
            else if (name == "_{resource_folder_sanitized}_file1_txt")
               return ResourceStream(_{resource_folder_sanitized}_file1_txt, _{resource_folder_sanitized}_file1_txt_size);

    """).strip() + "\n"
    )

    # TODO: there shouldn't be a leading underscore
    # TODO: use 4 spaces for indentation instead of 3
