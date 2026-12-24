#define PY_SSIZE_T_CLEAN
#include <Python.h>
#include <stdlib.h>

static PyObject* get_primes(PyObject* self, PyObject* args) {
    int n;
    if (!PyArg_ParseTuple(args, "i", &n)) {
        return NULL;
    }

    if (n <= 10000) {
        PyErr_SetString(PyExc_ValueError, "n must be greater than 10000");
        return NULL;
    }

    unsigned char* is_composite = (unsigned char*)calloc((size_t)n + 1, sizeof(unsigned char));
    if (!is_composite) {
        return PyErr_NoMemory();
    }

    is_composite[0] = 1;
    is_composite[1] = 1;

    for (long long p = 2; p * p <= n; ++p) {
        if (!is_composite[p]) {
            for (long long m = p * p; m <= n; m += p) {
                is_composite[m] = 1;
            }
        }
    }

    PyObject* prime_list = PyList_New(0);
    if (!prime_list) {
        free(is_composite);
        return NULL;
    }

    for (int i = 2; i <= n; ++i) {
        if (!is_composite[i]) {
            PyObject* num = PyLong_FromLong(i);
            if (!num || PyList_Append(prime_list, num) < 0) {
                Py_XDECREF(num);
                Py_DECREF(prime_list);
                free(is_composite);
                return NULL;
            }
            Py_DECREF(num);
        }
    }

    free(is_composite);
    return prime_list;
}

static PyMethodDef PrimeMethods[] = {
    {"get_primes", get_primes, METH_VARARGS, "Find all primes from 1 to n (n > 10000)"},
    {NULL, NULL, 0, NULL}
};

static struct PyModuleDef prime_module = {
    PyModuleDef_HEAD_INIT,
    "prime",
    "Fast prime sieve in pure C",
    -1,
    PrimeMethods
};

PyMODINIT_FUNC PyInit_prime(void) {
    return PyModule_Create(&prime_module);
}

