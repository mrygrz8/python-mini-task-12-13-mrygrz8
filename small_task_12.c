#include <Python.h>

PyObject *multiply(PyObject *a, PyObject *b) {
  Py_ssize_t n = PyList_Size(a);
  PyObject *result = PyList_New(0);
  if (!result)
    return NULL;

  for (Py_ssize_t i = 0; i < n; i++) {
    PyObject *a_row = PyList_GetItem(a, i);
    PyObject *row = PyList_New(0);
    if (!row) {
      Py_DECREF(result);
      return NULL;
    }

    for (Py_ssize_t j = 0; j < n; j++) {
      double sum = 0;
      for (Py_ssize_t k = 0; k < n; k++) {
        PyObject *b_row = PyList_GetItem(b, k);
        double x = PyFloat_AsDouble(PyList_GetItem(a_row, k));
        double y = PyFloat_AsDouble(PyList_GetItem(b_row, j));
        sum += x * y;
      }

      PyObject *item = PyFloat_FromDouble(sum);
      if (!item) {
        Py_DECREF(row);
        Py_DECREF(result);
        return NULL;
      }
      PyList_Append(row, item);
      Py_DECREF(item);
    }

    PyList_Append(result, row);
    Py_DECREF(row);
  }
  return result;
}

PyObject *foreign_matrix_power(PyObject *self, PyObject *args) {
  PyObject *a = PyTuple_GetItem(args, 0);
  PyObject *exponent = PyTuple_GetItem(args, 1);
  if (!a || !exponent)
    return NULL;

  long power = PyLong_AsLong(exponent);
  Py_ssize_t n = PyList_Size(a);
  if (power < 1 || n < 0 || PyTuple_Size(args) != 2)
    return NULL;

  for (Py_ssize_t i = 0; i < n; i++) {
    if (PyList_Size(PyList_GetItem(a, i)) != n)
      return NULL;
  }

  if (power == 1) {
    PyObject *result = PyList_New(0);
    if (!result)
      return NULL;

    for (Py_ssize_t i = 0; i < n; i++) {
      PyObject *a_row = PyList_GetItem(a, i);
      PyObject *row = PyList_New(0);
      if (!row) {
        Py_DECREF(result);
        return NULL;
      }
      for (Py_ssize_t j = 0; j < n; j++)
        PyList_Append(row, PyList_GetItem(a_row, j));

      PyList_Append(result, row);
      Py_DECREF(row);
    }
    return result;
  }

  PyObject *result = multiply(a, a);
  for (long i = 2; i < power && result; i++) {
    PyObject *next = multiply(result, a);
    Py_DECREF(result);
    result = next;
  }
  return result;
}

static PyMethodDef ForeignMethods[] = {
    {"foreign_matrix_power", foreign_matrix_power, METH_VARARGS, NULL},
    {NULL, NULL, 0, NULL}};

static struct PyModuleDef foreignmodule = {PyModuleDef_HEAD_INIT, "foreign",
                                           NULL, -1, ForeignMethods};

PyMODINIT_FUNC PyInit_foreign(void) { return PyModule_Create(&foreignmodule); }
