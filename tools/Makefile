all: format test

test: check-format check-lint check-typing unit-test

format: ruff isort

ruff:
	ruff format src tests

isort:
	isort .

check-format:
	ruff format --check src tests
	isort . --check

check-typing:
	mypy src tests

unit-test:
	pytest tests

check-lint:
	ruff check src tests
