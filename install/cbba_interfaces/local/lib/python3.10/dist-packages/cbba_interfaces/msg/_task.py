# generated from rosidl_generator_py/resource/_idl.py.em
# with input from cbba_interfaces:msg/Task.idl
# generated code does not contain a copyright notice


# Import statements for member types

# Member 'task_pre'
# Member 'task_after'
# Member 'pos'
import array  # noqa: E402, I100

import builtins  # noqa: E402, I100

import math  # noqa: E402, I100

import rosidl_parser.definition  # noqa: E402, I100


class Metaclass_Task(type):
    """Metaclass of message 'Task'."""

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
                'cbba_interfaces.msg.Task')
            logger.debug(
                'Failed to import needed modules for type support:\n' +
                traceback.format_exc())
        else:
            cls._CREATE_ROS_MESSAGE = module.create_ros_message_msg__msg__task
            cls._CONVERT_FROM_PY = module.convert_from_py_msg__msg__task
            cls._CONVERT_TO_PY = module.convert_to_py_msg__msg__task
            cls._TYPE_SUPPORT = module.type_support_msg__msg__task
            cls._DESTROY_ROS_MESSAGE = module.destroy_ros_message_msg__msg__task

    @classmethod
    def __prepare__(cls, name, bases, **kwargs):
        # list constant names here so that they appear in the help text of
        # the message class under "Data and other attributes defined here:"
        # as well as populate each message instance
        return {
        }


class Task(metaclass=Metaclass_Task):
    """Message class 'Task'."""

    __slots__ = [
        '_id',
        '_area_type',
        '_uav_type',
        '_load_type',
        '_temporal_type',
        '_task_pre',
        '_task_after',
        '_pos',
        '_reward',
        '_duration',
        '_start_deadline',
    ]

    _fields_and_field_types = {
        'id': 'int32',
        'area_type': 'int32',
        'uav_type': 'int32',
        'load_type': 'int32',
        'temporal_type': 'int32',
        'task_pre': 'sequence<int32>',
        'task_after': 'sequence<int32>',
        'pos': 'sequence<double>',
        'reward': 'double',
        'duration': 'double',
        'start_deadline': 'double',
    }

    SLOT_TYPES = (
        rosidl_parser.definition.BasicType('int32'),  # noqa: E501
        rosidl_parser.definition.BasicType('int32'),  # noqa: E501
        rosidl_parser.definition.BasicType('int32'),  # noqa: E501
        rosidl_parser.definition.BasicType('int32'),  # noqa: E501
        rosidl_parser.definition.BasicType('int32'),  # noqa: E501
        rosidl_parser.definition.UnboundedSequence(rosidl_parser.definition.BasicType('int32')),  # noqa: E501
        rosidl_parser.definition.UnboundedSequence(rosidl_parser.definition.BasicType('int32')),  # noqa: E501
        rosidl_parser.definition.UnboundedSequence(rosidl_parser.definition.BasicType('double')),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
    )

    def __init__(self, **kwargs):
        assert all('_' + key in self.__slots__ for key in kwargs.keys()), \
            'Invalid arguments passed to constructor: %s' % \
            ', '.join(sorted(k for k in kwargs.keys() if '_' + k not in self.__slots__))
        self.id = kwargs.get('id', int())
        self.area_type = kwargs.get('area_type', int())
        self.uav_type = kwargs.get('uav_type', int())
        self.load_type = kwargs.get('load_type', int())
        self.temporal_type = kwargs.get('temporal_type', int())
        self.task_pre = array.array('i', kwargs.get('task_pre', []))
        self.task_after = array.array('i', kwargs.get('task_after', []))
        self.pos = array.array('d', kwargs.get('pos', []))
        self.reward = kwargs.get('reward', float())
        self.duration = kwargs.get('duration', float())
        self.start_deadline = kwargs.get('start_deadline', float())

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
        if self.id != other.id:
            return False
        if self.area_type != other.area_type:
            return False
        if self.uav_type != other.uav_type:
            return False
        if self.load_type != other.load_type:
            return False
        if self.temporal_type != other.temporal_type:
            return False
        if self.task_pre != other.task_pre:
            return False
        if self.task_after != other.task_after:
            return False
        if self.pos != other.pos:
            return False
        if self.reward != other.reward:
            return False
        if self.duration != other.duration:
            return False
        if self.start_deadline != other.start_deadline:
            return False
        return True

    @classmethod
    def get_fields_and_field_types(cls):
        from copy import copy
        return copy(cls._fields_and_field_types)

    @builtins.property  # noqa: A003
    def id(self):  # noqa: A003
        """Message field 'id'."""
        return self._id

    @id.setter  # noqa: A003
    def id(self, value):  # noqa: A003
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'id' field must be of type 'int'"
            assert value >= -2147483648 and value < 2147483648, \
                "The 'id' field must be an integer in [-2147483648, 2147483647]"
        self._id = value

    @builtins.property
    def area_type(self):
        """Message field 'area_type'."""
        return self._area_type

    @area_type.setter
    def area_type(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'area_type' field must be of type 'int'"
            assert value >= -2147483648 and value < 2147483648, \
                "The 'area_type' field must be an integer in [-2147483648, 2147483647]"
        self._area_type = value

    @builtins.property
    def uav_type(self):
        """Message field 'uav_type'."""
        return self._uav_type

    @uav_type.setter
    def uav_type(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'uav_type' field must be of type 'int'"
            assert value >= -2147483648 and value < 2147483648, \
                "The 'uav_type' field must be an integer in [-2147483648, 2147483647]"
        self._uav_type = value

    @builtins.property
    def load_type(self):
        """Message field 'load_type'."""
        return self._load_type

    @load_type.setter
    def load_type(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'load_type' field must be of type 'int'"
            assert value >= -2147483648 and value < 2147483648, \
                "The 'load_type' field must be an integer in [-2147483648, 2147483647]"
        self._load_type = value

    @builtins.property
    def temporal_type(self):
        """Message field 'temporal_type'."""
        return self._temporal_type

    @temporal_type.setter
    def temporal_type(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'temporal_type' field must be of type 'int'"
            assert value >= -2147483648 and value < 2147483648, \
                "The 'temporal_type' field must be an integer in [-2147483648, 2147483647]"
        self._temporal_type = value

    @builtins.property
    def task_pre(self):
        """Message field 'task_pre'."""
        return self._task_pre

    @task_pre.setter
    def task_pre(self, value):
        if isinstance(value, array.array):
            assert value.typecode == 'i', \
                "The 'task_pre' array.array() must have the type code of 'i'"
            self._task_pre = value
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
                "The 'task_pre' field must be a set or sequence and each value of type 'int' and each integer in [-2147483648, 2147483647]"
        self._task_pre = array.array('i', value)

    @builtins.property
    def task_after(self):
        """Message field 'task_after'."""
        return self._task_after

    @task_after.setter
    def task_after(self, value):
        if isinstance(value, array.array):
            assert value.typecode == 'i', \
                "The 'task_after' array.array() must have the type code of 'i'"
            self._task_after = value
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
                "The 'task_after' field must be a set or sequence and each value of type 'int' and each integer in [-2147483648, 2147483647]"
        self._task_after = array.array('i', value)

    @builtins.property
    def pos(self):
        """Message field 'pos'."""
        return self._pos

    @pos.setter
    def pos(self, value):
        if isinstance(value, array.array):
            assert value.typecode == 'd', \
                "The 'pos' array.array() must have the type code of 'd'"
            self._pos = value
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
                 all(isinstance(v, float) for v in value) and
                 all(not (val < -1.7976931348623157e+308 or val > 1.7976931348623157e+308) or math.isinf(val) for val in value)), \
                "The 'pos' field must be a set or sequence and each value of type 'float' and each double in [-179769313486231570814527423731704356798070567525844996598917476803157260780028538760589558632766878171540458953514382464234321326889464182768467546703537516986049910576551282076245490090389328944075868508455133942304583236903222948165808559332123348274797826204144723168738177180919299881250404026184124858368.000000, 179769313486231570814527423731704356798070567525844996598917476803157260780028538760589558632766878171540458953514382464234321326889464182768467546703537516986049910576551282076245490090389328944075868508455133942304583236903222948165808559332123348274797826204144723168738177180919299881250404026184124858368.000000]"
        self._pos = array.array('d', value)

    @builtins.property
    def reward(self):
        """Message field 'reward'."""
        return self._reward

    @reward.setter
    def reward(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'reward' field must be of type 'float'"
            assert not (value < -1.7976931348623157e+308 or value > 1.7976931348623157e+308) or math.isinf(value), \
                "The 'reward' field must be a double in [-1.7976931348623157e+308, 1.7976931348623157e+308]"
        self._reward = value

    @builtins.property
    def duration(self):
        """Message field 'duration'."""
        return self._duration

    @duration.setter
    def duration(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'duration' field must be of type 'float'"
            assert not (value < -1.7976931348623157e+308 or value > 1.7976931348623157e+308) or math.isinf(value), \
                "The 'duration' field must be a double in [-1.7976931348623157e+308, 1.7976931348623157e+308]"
        self._duration = value

    @builtins.property
    def start_deadline(self):
        """Message field 'start_deadline'."""
        return self._start_deadline

    @start_deadline.setter
    def start_deadline(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'start_deadline' field must be of type 'float'"
            assert not (value < -1.7976931348623157e+308 or value > 1.7976931348623157e+308) or math.isinf(value), \
                "The 'start_deadline' field must be a double in [-1.7976931348623157e+308, 1.7976931348623157e+308]"
        self._start_deadline = value
