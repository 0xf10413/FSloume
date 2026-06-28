import pytest

import tools.objectify as objectify


def test_sanitize_filename_simple() -> None:
    assert objectify.sanitize_filename("tmp/fcomics-test.bin") == "tmp_fcomics_test_bin"


@pytest.mark.skip(reason="Feature will be implemented in a later commit")
def test_sanitize_filename_no_leading_underscore() -> None:
    # Names starting with _ are reserved in C, so we should avoid them
    assert (
        objectify.sanitize_filename("/tmp/fcomics-test.bin") == "tmp_fcomics_test_bin"
    )

    assert (
        objectify.sanitize_filename("./tmp/fcomics-test.bin") == "tmp_fcomics_test_bin"
    )
