# prime_ext

A small exercise in writing Python extension modules in C and in C++.
Both implementations provide the same function: `get_primes(n)`, which
returns all prime numbers from 2 to `n` using the
[Sieve of Eratosthenes](https://en.wikipedia.org/wiki/Sieve_of_Eratosthenes).

- `c/` — pure C, using the raw [CPython C API](https://docs.python.org/3/c-api/)
- `cpp/` — C++, using [pybind11](https://github.com/pybind/pybind11)

## Layout

```
prime_ext/
├── c/
│   ├── prime.c           # C implementation (CPython C API)
│   ├── setup.py
│   └── pyproject.toml
├── cpp/
│   ├── prime.cpp         # C++ implementation (pybind11)
│   ├── setup.py
│   └── pyproject.toml
├── README.md
├── LICENSE
└── .gitignore
```

## Requirements

- Python 3.8+ with development headers
- A C compiler (GCC/Clang) for `c/`
- A C++ compiler and pybind11 for `cpp/` (pybind11 is pulled in automatically
  via `pyproject.toml`)

## Build and try

Both subprojects build a module named `prime`, so install or test them one
at a time, each from inside its own directory.

### C version

```bash
cd c
pip install .
python -c "import prime; print(prime.get_primes(20000)[:5])"
```

### C++ version

```bash
cd cpp
pip install .
python -c "import prime; print(prime.get_primes(20000)[:5])"
```

To switch versions, uninstall first:

```bash
pip uninstall prime
```

For quick iteration you can also build in place instead of installing:

```bash
python setup.py build_ext --inplace
```

## Usage

```python
import prime

prime.get_primes(20000)
# [2, 3, 5, 7, 11, ...]
```

`n` must be greater than 10000 (enforced by both implementations with a
`ValueError` / `std::invalid_argument`).

## How the sieve works

1. Allocate a flag array of size `n + 1`, all entries marked prime.
2. For each `p` from 2 up to `sqrt(n)`: if `p` is still prime, mark every
   multiple `p*p, p*p + p, ...` as composite.
3. Collect indices still marked prime — that is the answer.

Time complexity is O(n log log n), memory is O(n) bytes.

## License

[MIT](LICENSE)
