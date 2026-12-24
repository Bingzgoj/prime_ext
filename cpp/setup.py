from setuptools import Extension, setup
import pybind11

ext_modules = [
    Extension(
        "prime",
        sources=["prime.cpp"],
        include_dirs=[pybind11.get_include()],
        language="c++",
    ),
]

setup(
    name="prime",
    version="0.0.1",
    ext_modules=ext_modules,
)

