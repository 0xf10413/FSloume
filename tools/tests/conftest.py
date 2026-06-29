from pathlib import Path

import pytest


@pytest.fixture
def rc_output_folders(tmp_path: Path) -> tuple[Path, Path]:
    "Creates an (input) resources directory and an output directory"
    resource_folder = tmp_path / "resources"
    resource_folder.mkdir()

    output_folder = tmp_path / "output"
    output_folder.mkdir()

    return (resource_folder, output_folder)
