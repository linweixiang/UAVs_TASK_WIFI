// generated from rosidl_generator_py/resource/_idl_support.c.em
// with input from cbba_interfaces:msg/CBBAState.idl
// generated code does not contain a copyright notice
#define NPY_NO_DEPRECATED_API NPY_1_7_API_VERSION
#include <Python.h>
#include <stdbool.h>
#ifndef _WIN32
# pragma GCC diagnostic push
# pragma GCC diagnostic ignored "-Wunused-function"
#endif
#include "numpy/ndarrayobject.h"
#ifndef _WIN32
# pragma GCC diagnostic pop
#endif
#include "rosidl_runtime_c/visibility_control.h"
#include "cbba_interfaces/msg/detail/cbba_state__struct.h"
#include "cbba_interfaces/msg/detail/cbba_state__functions.h"

#include "rosidl_runtime_c/primitives_sequence.h"
#include "rosidl_runtime_c/primitives_sequence_functions.h"

// Nested array functions includes
#include "cbba_interfaces/msg/detail/cbba_task_bid__functions.h"
#include "cbba_interfaces/msg/detail/cbba_time_stamp__functions.h"
// end nested array functions include
bool cbba_interfaces__msg__cbba_task_bid__convert_from_py(PyObject * _pymsg, void * _ros_message);
PyObject * cbba_interfaces__msg__cbba_task_bid__convert_to_py(void * raw_ros_message);
bool cbba_interfaces__msg__cbba_time_stamp__convert_from_py(PyObject * _pymsg, void * _ros_message);
PyObject * cbba_interfaces__msg__cbba_time_stamp__convert_to_py(void * raw_ros_message);

ROSIDL_GENERATOR_C_EXPORT
bool cbba_interfaces__msg__cbba_state__convert_from_py(PyObject * _pymsg, void * _ros_message)
{
  // check that the passed message is of the expected Python class
  {
    char full_classname_dest[42];
    {
      char * class_name = NULL;
      char * module_name = NULL;
      {
        PyObject * class_attr = PyObject_GetAttrString(_pymsg, "__class__");
        if (class_attr) {
          PyObject * name_attr = PyObject_GetAttrString(class_attr, "__name__");
          if (name_attr) {
            class_name = (char *)PyUnicode_1BYTE_DATA(name_attr);
            Py_DECREF(name_attr);
          }
          PyObject * module_attr = PyObject_GetAttrString(class_attr, "__module__");
          if (module_attr) {
            module_name = (char *)PyUnicode_1BYTE_DATA(module_attr);
            Py_DECREF(module_attr);
          }
          Py_DECREF(class_attr);
        }
      }
      if (!class_name || !module_name) {
        return false;
      }
      snprintf(full_classname_dest, sizeof(full_classname_dest), "%s.%s", module_name, class_name);
    }
    assert(strncmp("cbba_interfaces.msg._cbba_state.CBBAState", full_classname_dest, 41) == 0);
  }
  cbba_interfaces__msg__CBBAState * ros_message = _ros_message;
  {  // agent_id
    PyObject * field = PyObject_GetAttrString(_pymsg, "agent_id");
    if (!field) {
      return false;
    }
    assert(PyLong_Check(field));
    ros_message->agent_id = (int32_t)PyLong_AsLong(field);
    Py_DECREF(field);
  }
  {  // timestamp
    PyObject * field = PyObject_GetAttrString(_pymsg, "timestamp");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->timestamp = PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // is_converged
    PyObject * field = PyObject_GetAttrString(_pymsg, "is_converged");
    if (!field) {
      return false;
    }
    assert(PyBool_Check(field));
    ros_message->is_converged = (Py_True == field);
    Py_DECREF(field);
  }
  {  // task_bid_list
    PyObject * field = PyObject_GetAttrString(_pymsg, "task_bid_list");
    if (!field) {
      return false;
    }
    PyObject * seq_field = PySequence_Fast(field, "expected a sequence in 'task_bid_list'");
    if (!seq_field) {
      Py_DECREF(field);
      return false;
    }
    Py_ssize_t size = PySequence_Size(field);
    if (-1 == size) {
      Py_DECREF(seq_field);
      Py_DECREF(field);
      return false;
    }
    if (!cbba_interfaces__msg__CBBATaskBid__Sequence__init(&(ros_message->task_bid_list), size)) {
      PyErr_SetString(PyExc_RuntimeError, "unable to create cbba_interfaces__msg__CBBATaskBid__Sequence ros_message");
      Py_DECREF(seq_field);
      Py_DECREF(field);
      return false;
    }
    cbba_interfaces__msg__CBBATaskBid * dest = ros_message->task_bid_list.data;
    for (Py_ssize_t i = 0; i < size; ++i) {
      if (!cbba_interfaces__msg__cbba_task_bid__convert_from_py(PySequence_Fast_GET_ITEM(seq_field, i), &dest[i])) {
        Py_DECREF(seq_field);
        Py_DECREF(field);
        return false;
      }
    }
    Py_DECREF(seq_field);
    Py_DECREF(field);
  }
  {  // uav_timestamp_list
    PyObject * field = PyObject_GetAttrString(_pymsg, "uav_timestamp_list");
    if (!field) {
      return false;
    }
    PyObject * seq_field = PySequence_Fast(field, "expected a sequence in 'uav_timestamp_list'");
    if (!seq_field) {
      Py_DECREF(field);
      return false;
    }
    Py_ssize_t size = PySequence_Size(field);
    if (-1 == size) {
      Py_DECREF(seq_field);
      Py_DECREF(field);
      return false;
    }
    if (!cbba_interfaces__msg__CBBATimeStamp__Sequence__init(&(ros_message->uav_timestamp_list), size)) {
      PyErr_SetString(PyExc_RuntimeError, "unable to create cbba_interfaces__msg__CBBATimeStamp__Sequence ros_message");
      Py_DECREF(seq_field);
      Py_DECREF(field);
      return false;
    }
    cbba_interfaces__msg__CBBATimeStamp * dest = ros_message->uav_timestamp_list.data;
    for (Py_ssize_t i = 0; i < size; ++i) {
      if (!cbba_interfaces__msg__cbba_time_stamp__convert_from_py(PySequence_Fast_GET_ITEM(seq_field, i), &dest[i])) {
        Py_DECREF(seq_field);
        Py_DECREF(field);
        return false;
      }
    }
    Py_DECREF(seq_field);
    Py_DECREF(field);
  }

  return true;
}

ROSIDL_GENERATOR_C_EXPORT
PyObject * cbba_interfaces__msg__cbba_state__convert_to_py(void * raw_ros_message)
{
  /* NOTE(esteve): Call constructor of CBBAState */
  PyObject * _pymessage = NULL;
  {
    PyObject * pymessage_module = PyImport_ImportModule("cbba_interfaces.msg._cbba_state");
    assert(pymessage_module);
    PyObject * pymessage_class = PyObject_GetAttrString(pymessage_module, "CBBAState");
    assert(pymessage_class);
    Py_DECREF(pymessage_module);
    _pymessage = PyObject_CallObject(pymessage_class, NULL);
    Py_DECREF(pymessage_class);
    if (!_pymessage) {
      return NULL;
    }
  }
  cbba_interfaces__msg__CBBAState * ros_message = (cbba_interfaces__msg__CBBAState *)raw_ros_message;
  {  // agent_id
    PyObject * field = NULL;
    field = PyLong_FromLong(ros_message->agent_id);
    {
      int rc = PyObject_SetAttrString(_pymessage, "agent_id", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // timestamp
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->timestamp);
    {
      int rc = PyObject_SetAttrString(_pymessage, "timestamp", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // is_converged
    PyObject * field = NULL;
    field = PyBool_FromLong(ros_message->is_converged ? 1 : 0);
    {
      int rc = PyObject_SetAttrString(_pymessage, "is_converged", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // task_bid_list
    PyObject * field = NULL;
    size_t size = ros_message->task_bid_list.size;
    field = PyList_New(size);
    if (!field) {
      return NULL;
    }
    cbba_interfaces__msg__CBBATaskBid * item;
    for (size_t i = 0; i < size; ++i) {
      item = &(ros_message->task_bid_list.data[i]);
      PyObject * pyitem = cbba_interfaces__msg__cbba_task_bid__convert_to_py(item);
      if (!pyitem) {
        Py_DECREF(field);
        return NULL;
      }
      int rc = PyList_SetItem(field, i, pyitem);
      (void)rc;
      assert(rc == 0);
    }
    assert(PySequence_Check(field));
    {
      int rc = PyObject_SetAttrString(_pymessage, "task_bid_list", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // uav_timestamp_list
    PyObject * field = NULL;
    size_t size = ros_message->uav_timestamp_list.size;
    field = PyList_New(size);
    if (!field) {
      return NULL;
    }
    cbba_interfaces__msg__CBBATimeStamp * item;
    for (size_t i = 0; i < size; ++i) {
      item = &(ros_message->uav_timestamp_list.data[i]);
      PyObject * pyitem = cbba_interfaces__msg__cbba_time_stamp__convert_to_py(item);
      if (!pyitem) {
        Py_DECREF(field);
        return NULL;
      }
      int rc = PyList_SetItem(field, i, pyitem);
      (void)rc;
      assert(rc == 0);
    }
    assert(PySequence_Check(field));
    {
      int rc = PyObject_SetAttrString(_pymessage, "uav_timestamp_list", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }

  // ownership of _pymessage is transferred to the caller
  return _pymessage;
}
