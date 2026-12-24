from setuptools import Extension, setup

setup(
    name="prime",
    version="0.0.1",
    ext_modules=[Extension("prime", sources=["prime.c"])],
)

