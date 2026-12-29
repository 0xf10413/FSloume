from pathlib import Path
from textwrap import dedent

from tools import objectify


def test_cppify_basic(rc_output_folders: tuple[Path, Path]) -> None:
    resource_folder, output_folder = rc_output_folders

    (resource_folder / "file1.txt").touch()
    (resource_folder / "file2.txt").touch()

    objectify.cppify(str(resource_folder), str(output_folder))

    with open(output_folder / "rc_manager.inc", "r") as f:
        content = f.read()

    resource_folder_sanitized = objectify.sanitize_filename(str(resource_folder))

    assert (
        content
        == dedent(f"""
            if (name == "{resource_folder_sanitized}_file1_txt")
                return ResourceStream({resource_folder_sanitized}_file1_txt, {resource_folder_sanitized}_file1_txt_size);
            else if (name == "{resource_folder_sanitized}_file2_txt")
                return ResourceStream({resource_folder_sanitized}_file2_txt, {resource_folder_sanitized}_file2_txt_size);

    """).strip()
        + "\n"
    )
