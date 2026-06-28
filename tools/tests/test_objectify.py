import pathlib
from textwrap import dedent

import tools.objectify as objectify


def test_objectify_basic_resource(tmp_path: pathlib.Path) -> None:
    with open(tmp_path / "basic_resource.bin", "wb") as f:
        f.write(b"\xde\xad\xbe\xef")

    objectify.objectify(
        str(tmp_path / "basic_resource.bin"), str(tmp_path / "basic_resource.c")
    )

    with open(tmp_path / "basic_resource.c", "r") as f:
        content = f.read()

    tmp_path_prefix = str(tmp_path).replace("/", "_").replace("-", "_")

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
