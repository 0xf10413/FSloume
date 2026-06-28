import pathlib
from textwrap import dedent

import tools.objectify as objectify


def test_objectify_no_overflow(tmp_path: pathlib.Path) -> None:
    # Simple test to showcase objectify's main feature

    with open(tmp_path / "basic_resource.bin", "wb") as f:
        f.write(b"\xde\xad\xbe\xef")

    objectify.objectify(
        str(tmp_path / "basic_resource.bin"), str(tmp_path / "basic_resource.c"), 10
    )

    with open(tmp_path / "basic_resource.c", "r") as f:
        content = f.read()

    tmp_path_prefix = objectify.sanitize_filename(str(tmp_path))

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
        """.format(tmp_path_prefix=tmp_path_prefix)
        ).lstrip()
    )


def test_objectify_overflow(tmp_path: pathlib.Path) -> None:
    # Same as previous test, but now the data does not fit in a single array

    with open(tmp_path / "basic_resource.bin", "wb") as f:
        f.write(b"\xde\xad\xbe\xef")

    objectify.objectify(
        str(tmp_path / "basic_resource.bin"), str(tmp_path / "basic_resource.c"), 2
    )

    with open(tmp_path / "basic_resource.c", "r") as f:
        content = f.read()

    tmp_path_prefix = objectify.sanitize_filename(str(tmp_path))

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
        """.format(tmp_path_prefix=tmp_path_prefix)
        ).lstrip()
    )


def test_objectify_overflow_with_extra_bytes(tmp_path: pathlib.Path) -> None:
    # Same as previous test, but there's an "incomplete" array to be generated

    with open(tmp_path / "basic_resource.bin", "wb") as f:
        f.write(b"\xde\xad\xbe\xef\xde")

    objectify.objectify(
        str(tmp_path / "basic_resource.bin"), str(tmp_path / "basic_resource.c"), 2
    )

    with open(tmp_path / "basic_resource.c", "r") as f:
        content = f.read()

    tmp_path_prefix = objectify.sanitize_filename(str(tmp_path))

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


def test_objectify_overflow_with_incomplete_array(tmp_path: pathlib.Path) -> None:
    # Advanced use case:
    # - More than one array is needed
    # - The last array is incomplete (not filled to the max size)

    with open(tmp_path / "basic_resource.bin", "wb") as f:
        f.write(b"\xde\xad\xbe\xef\xef\xef" * 2)

    objectify.objectify(
        str(tmp_path / "basic_resource.bin"), str(tmp_path / "basic_resource.c"), 6
    )

    with open(tmp_path / "basic_resource.c", "r") as f:
        content = f.read()

    tmp_path_prefix = objectify.sanitize_filename(str(tmp_path))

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


# TODO: test headerify
# TODO: test cppify
