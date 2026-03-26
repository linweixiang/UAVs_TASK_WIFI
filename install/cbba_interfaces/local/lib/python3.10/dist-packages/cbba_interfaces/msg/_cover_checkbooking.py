# generated from rosidl_generator_py/resource/_idl.py.em
# with input from cbba_interfaces:msg/CoverCheckbooking.idl
# generated code does not contain a copyright notice


# Import statements for member types

# Member 'grid_indices'
import array  # noqa: E402, I100

import builtins  # noqa: E402, I100

import math  # noqa: E402, I100

import rosidl_parser.definition  # noqa: E402, I100


class Metaclass_CoverCheckbooking(type):
    """Metaclass of message 'CoverCheckbooking'."""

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
                'cbba_interfaces.msg.CoverCheckbooking')
            logger.debug(
                'Failed to import needed modules for type support:\n' +
                traceback.format_exc())
        else:
            cls._CREATE_ROS_MESSAGE = module.create_ros_message_msg__msg__cover_checkbooking
            cls._CONVERT_FROM_PY = module.convert_from_py_msg__msg__cover_checkbooking
            cls._CONVERT_TO_PY = module.convert_to_py_msg__msg__cover_checkbooking
            cls._TYPE_SUPPORT = module.type_support_msg__msg__cover_checkbooking
            cls._DESTROY_ROS_MESSAGE = module.destroy_ros_message_msg__msg__cover_checkbooking

    @classmethod
    def __prepare__(cls, name, bases, **kwargs):
        # list constant names here so that they appear in the help text of
        # the message class under "Data and other attributes defined here:"
        # as well as populate each message instance
        return {
        }


class CoverCheckbooking(metaclass=Metaclass_CoverCheckbooking):
    """Message class 'CoverCheckbooking'."""

    __slots__ = [
        '_seq_id',
        '_uav_id',
        '_timestamp',
        '_grid_indices',
    ]

    _fields_and_field_types = {
        'seq_id': 'int32',
        'uav_id': 'int32',
        'timestamp': 'double',
        'grid_indices': 'sequence<int32>',
    }

    SLOT_TYPES = (
        rosidl_parser.definition.BasicType('int32'),  # noqa: E501
        rosidl_parser.definition.BasicType('int32'),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
        rosidl_parser.definition.UnboundedSequence(rosidl_parser.definition.BasicType('int32')),  # noqa: E501
    )

    def __init__(self, **kwargs):
        assert all('_' + key in self.__slots__ for key in kwargs.keys()), \
            'Invalid arguments passed to constructor: %s' % \
            ', '.join(sorted(k for k in kwargs.keys() if '_' + k not in self.__slots__))
        self.seq_id = kwargs.get('seq_id', int())
        self.uav_id = kwargs.get('uav_id', int())
        self.timestamp = kwargs.get('timestamp', float())
        self.grid_indices = array.array('i', kwargs.get('grid_indices', []))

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
        if self.seq_id != other.seq_id:
            return False
        if self.uav_id != other.uav_id:
            return False
        if self.timestamp != other.timestamp:
            return False
        if self.grid_indices != other.grid_indices:
            return False
        return True

    @classmethod
    def get_fields_and_field_types(cls):
        from copy import copy
        return copy(cls._fields_and_field_types)

    @builtins.property
    def seq_id(self):
        """Message field 'seq_id'."""
        return self._seq_id

    @seq_id.setter
    def seq_id(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'seq_id' field must be of type 'int'"
            assert value >= -2147483648 and value < 2147483648, \
                "The 'seq_id' field must be an integer in [-2147483648, 2147483647]"
        self._seq_id = value

    @builtins.property
    def uav_id(self):
        """Message field 'uav_id'."""
        return self._uav_id

    @uav_id.setter
    def uav_id(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'uav_id' field must be of type 'int'"
            assert value >= -2147483648 and value < 2147483648, \
                "The 'uav_id' field must be an integer in [-2147483648, 2147483647]"
        self._uav_id = value

    @builtins.property
    def timestamp(self):
        """Message field 'timestamp'."""
        return self._timestamp

    @timestamp.setter
    def timestamp(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'timestamp' field must be of type 'float'"
            assert not (value < -1.7976931348623157e+308 or value > 1.7976931348623157e+308) or math.isinf(value), \
                "The 'timestamp' field must be a double in [-1.7976931348623157e+308, 1.7976931348623157e+308]"
        self._timestamp = value

    @builtins.property
    def grid_indices(self):
        """Message field 'grid_indices'."""
        return self._grid_indices

    @grid_indices.setter
    def grid_indices(self, value):
        if isinstance(value, array.array):
            assert value.typecode == 'i', \
                "The 'grid_indices' array.array() must have the type code of 'i'"
            self._grid_indices = value
            return
        if __debug__:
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
                 all(isinstance(v, int) for v in value) and
                 all(val >= -2147483648 and val < 2147483648 for val in value)), \
                "The 'grid_indices' field must be a set or sequence and each value of type 'int' and each integer in [-2147483648, 2147483647]"
        self._grid_indices = array.array('i', value)
