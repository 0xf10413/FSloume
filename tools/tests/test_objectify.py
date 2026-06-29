from pathlib import Path
from textwrap import dedent

from tools import objectify


def test_objectify_no_overflow(rc_output_folders: tuple[Path, Path]) -> None:
    # Simple test to showcase objectify's main feature
    resource_folder, output_folder = rc_output_folders

    with open(resource_folder / "basic_resource.bin", "wb") as f:
        f.write(b"\xde\xad\xbe\xef")

    objectify.objectify(str(resource_folder), str(output_folder), 10)

    with open(output_folder / "rc.c", "r") as f:
        content = f.read()

    rc_path_prefix = objectify.sanitize_filename(str(resource_folder))

    assert (
        content
        == dedent(
            """
        #include <stddef.h> // For size_t

        const char {tmp_path_prefix}_basic_resource_bin_0 [] =
            "\\xde\\xad\\xbe\\xef"
        ;

        const char *{tmp_path_prefix}_basic_resource_bin [2] = {{
            {tmp_path_prefix}_basic_resource_bin_0,
            0,
        }};

        const size_t {tmp_path_prefix}_basic_resource_bin_size = 4;

        """.format(tmp_path_prefix=rc_path_prefix)
        ).lstrip()
    )


def test_objectify_overflow(rc_output_folders: tuple[Path, Path]) -> None:
    # Same as previous test, but now the data does not fit in a single array
    resource_folder, output_folder = rc_output_folders

    with open(resource_folder / "basic_resource.bin", "wb") as f:
        f.write(b"\xde\xad\xbe\xef")

    objectify.objectify(str(resource_folder), str(output_folder), 2)

    with open(output_folder / "rc.c", "r") as f:
        content = f.read()

    resource_path_prefix = objectify.sanitize_filename(str(resource_folder))

    assert (
        content
        == dedent(
            """
        #include <stddef.h> // For size_t

        const char {tmp_path_prefix}_basic_resource_bin_0 [] =
            "\\xde\\xad"
        ;

        const char {tmp_path_prefix}_basic_resource_bin_1 [] =
            "\\xbe\\xef"
        ;

        const char *{tmp_path_prefix}_basic_resource_bin [3] = {{
            {tmp_path_prefix}_basic_resource_bin_0,
            {tmp_path_prefix}_basic_resource_bin_1,
            0,
        }};

        const size_t {tmp_path_prefix}_basic_resource_bin_size = 4;

        """.format(tmp_path_prefix=resource_path_prefix)
        ).lstrip()
    )


def test_objectify_overflow_with_extra_bytes(
    rc_output_folders: tuple[Path, Path],
) -> None:
    # Same as previous test, but there's an "incomplete" array to be generated
    resource_folder, output_folder = rc_output_folders

    with open(resource_folder / "basic_resource.bin", "wb") as f:
        f.write(b"\xde\xad\xbe\xef\xde")

    objectify.objectify(str(resource_folder), str(output_folder), 2)

    with open(output_folder / "rc.c", "r") as f:
        content = f.read()

    tmp_path_prefix = objectify.sanitize_filename(str(resource_folder))

    assert (
        content
        == dedent(
            """
        #include <stddef.h> // For size_t

        const char {tmp_path_prefix}_basic_resource_bin_0 [] =
            "\\xde\\xad"
        ;

        const char {tmp_path_prefix}_basic_resource_bin_1 [] =
            "\\xbe\\xef"
        ;

        const char {tmp_path_prefix}_basic_resource_bin_2 [] =
            "\\xde"
        ;

        const char *{tmp_path_prefix}_basic_resource_bin [4] = {{
            {tmp_path_prefix}_basic_resource_bin_0,
            {tmp_path_prefix}_basic_resource_bin_1,
            {tmp_path_prefix}_basic_resource_bin_2,
            0,
        }};

        const size_t {tmp_path_prefix}_basic_resource_bin_size = 5;

        """.format(tmp_path_prefix=tmp_path_prefix)
        ).lstrip()
    )


def test_objectify_overflow_with_incomplete_array(
    rc_output_folders: tuple[Path, Path],
) -> None:
    # Advanced use case:
    # - More than one array is needed
    # - The last array is incomplete (not filled to the max size)
    resource_folder, output_folder = rc_output_folders

    with open(resource_folder / "basic_resource.bin", "wb") as f:
        f.write(b"\xde\xad\xbe\xef\xef\xef" * 2)

    objectify.objectify(str(resource_folder), str(output_folder), 6)

    with open(output_folder / "rc.c", "r") as f:
        content = f.read()

    tmp_path_prefix = objectify.sanitize_filename(str(resource_folder))

    assert (
        content
        == dedent(
            """
        #include <stddef.h> // For size_t

        const char {tmp_path_prefix}_basic_resource_bin_0 [] =
            "\\xde\\xad\\xbe\\xef\\xef"
            "\\xef"
        ;

        const char {tmp_path_prefix}_basic_resource_bin_1 [] =
            "\\xde\\xad\\xbe\\xef\\xef"
            "\\xef"
        ;

        const char *{tmp_path_prefix}_basic_resource_bin [3] = {{
            {tmp_path_prefix}_basic_resource_bin_0,
            {tmp_path_prefix}_basic_resource_bin_1,
            0,
        }};

        const size_t {tmp_path_prefix}_basic_resource_bin_size = 12;

        """.format(tmp_path_prefix=tmp_path_prefix)
        ).lstrip()
    )


def test_objectify_multi_files(rc_output_folders: tuple[Path, Path]) -> None:
    # Simple test to showcase objectify's main feature
    resource_folder, output_folder = rc_output_folders

    with open(resource_folder / "basic_resource.bin", "wb") as f:
        f.write(b"\xde\xad\xbe\xef")

    with open(resource_folder / "better_resource.bin", "wb") as f:
        f.write(b"\xef\xbe\xad\xde")

    objectify.objectify(str(resource_folder), str(output_folder), 10)

    with open(output_folder / "rc.c", "r") as f:
        content = f.read()

    rc_path_prefix = objectify.sanitize_filename(str(resource_folder))

    assert (
        content
        == dedent(
            """
        #include <stddef.h> // For size_t

        const char {tmp_path_prefix}_better_resource_bin_0 [] =
            "\\xef\\xbe\\xad\\xde"
        ;

        const char *{tmp_path_prefix}_better_resource_bin [2] = {{
            {tmp_path_prefix}_better_resource_bin_0,
            0,
        }};

        const size_t {tmp_path_prefix}_better_resource_bin_size = 4;

        const char {tmp_path_prefix}_basic_resource_bin_0 [] =
            "\\xde\\xad\\xbe\\xef"
        ;

        const char *{tmp_path_prefix}_basic_resource_bin [2] = {{
            {tmp_path_prefix}_basic_resource_bin_0,
            0,
        }};

        const size_t {tmp_path_prefix}_basic_resource_bin_size = 4;

        """.format(tmp_path_prefix=rc_path_prefix)
        ).lstrip()
    )
