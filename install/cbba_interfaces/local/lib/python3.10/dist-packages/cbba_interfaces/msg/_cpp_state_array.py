# generated from rosidl_generator_py/resource/_idl.py.em
# with input from cbba_interfaces:msg/CPPStateArray.idl
# generated code does not contain a copyright notice


# Import statements for member types

import builtins  # noqa: E402, I100

import rosidl_parser.definition  # noqa: E402, I100


class Metaclass_CPPStateArray(type):
    """Metaclass of message 'CPPStateArray'."""

    _CREATE_ROS_MESSAGE = None
    _CONVERT_FROM_PY = None
    _CONVERT_TO_PY = None
    _DESTROY_ROS_MESSAGE = None
    _TYPE_SUPPORT = None

    __constants = {
    }

    @classmethod
    def __import_type_support__(cls):
        try:
            from rosidl_generator_py import import_type_support
            module = import_type_support('cbba_interfaces')
        except ImportError:
            import logging
            import traceback
            logger = logging.getLogger(
                'cbba_interfaces.msg.CPPStateArray')
            logger.debug(
                'Failed to import needed modules for type support:\n' +
                traceback.format_exc())
        else:
            cls._CREATE_ROS_MESSAGE = module.create_ros_message_msg__msg__cpp_state_array
            cls._CONVERT_FROM_PY = module.convert_from_py_msg__msg__cpp_state_array
            cls._CONVERT_TO_PY = module.convert_to_py_msg__msg__cpp_state_array
            cls._TYPE_SUPPORT = module.type_support_msg__msg__cpp_state_array
            cls._DESTROY_ROS_MESSAGE = module.destroy_ros_message_msg__msg__cpp_state_array

            from cbba_interfaces.msg import CPPState
            if CPPState.__class__._TYPE_SUPPORT is None:
                CPPState.__class__.__import_type_support__()

    @classmethod
    def __prepare__(cls, name, bases, **kwargs):
        # list constant names here so that they appear in the help text of
        # the message class under "Data and other attributes defined here:"
        # as well as populate each message instance
        return {
        }


class CPPStateArray(metaclass=Metaclass_CPPStateArray):
    """Message class 'CPPStateArray'."""

    __slots__ = [
        '_cpp_states',
    ]

    _fields_and_field_types = {
        'cpp_states': 'sequence<cbba_interfaces/CPPState>',
    }

    SLOT_TYPES = (
        rosidl_parser.definition.UnboundedSequence(rosidl_parser.definition.NamespacedType(['cbba_interfaces', 'msg'], 'CPPState')),  # noqa: E501
    )

    def __init__(self, **kwargs):
        assert all('_' + key in self.__slots__ for key in kwargs.keys()), \
            'Invalid arguments passed to constructor: %s' % \
            ', '.join(sorted(k for k in kwargs.keys() if '_' + k not in self.__slots__))
        self.cpp_states = kwargs.get('cpp_states', [])

    def __repr__(self):
        typename = self.__class__.__module__.split('.')
        typename.pop()
        typename.append(self.__class__.__name__)
        args = []
        for s, t in zip(self.__slots__, self.SLOT_TYPES):
            field = getattr(self, s)
            fieldstr = repr(field)
            # We use Python array type for fields that can be directly stored
            # in them, and "normal" sequences for everything else.  If it is
            # a type that we store in an array, strip off the 'array' portion.
            if (
                isinstance(t, rosidl_parser.definition.AbstractSequence) and
                isinstance(t.value_type, rosidl_parser.definition.BasicType) and
                t.value_type.typename in ['float', 'double', 'int8', 'uint8', 'int16', 'uint16', 'int32', 'uint32', 'int64', 'uint64']
            ):
                if len(field) == 0:
                    fieldstr = '[]'
                else:
                    assert fieldstr.startswith('array(')
                    prefix = "array('X', "
                    suffix = ')'
                    fieldstr = fieldstr[len(prefix):-len(suffix)]
            args.append(s[1:] + '=' + fieldstr)
        return '%s(%s)' % ('.'.join(typename), ', '.join(args))

    def __eq__(self, other):
        if not isinstance(other, self.__class__):
            return False
        if self.cpp_states != other.cpp_states:
            return False
        return True

    @classmethod
    def get_fields_and_field_types(cls):
        from copy import copy
        return copy(cls._fields_and_field_types)

    @builtins.property
    def cpp_states(self):
        """Message field 'cpp_states'."""
        return self._cpp_states

    @cpp_states.setter
    def cpp_states(self, value):
        if __debug__:
            from cbba_interfaces.msg import CPPState
            from collections.abc import Sequence
            from collections.abc import Set
            from collections import UserList
            from collections import UserString
            assert \
                ((isinstance(value, Sequence) or
                  isinstance(value, Set) or
                  isinstance(value, UserList)) and
                 not isinstance(value, str) and
                 not isinstance(value, UserString) and
                 all(isinstance(v, CPPState) for v in value) and
                 True), \
                "The 'cpp_states' field must be a set or sequence and each value of type 'CPPState'"
        self._cpp_states = value
