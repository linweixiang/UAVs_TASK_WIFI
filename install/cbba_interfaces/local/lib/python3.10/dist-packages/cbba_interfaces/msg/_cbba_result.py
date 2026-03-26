# generated from rosidl_generator_py/resource/_idl.py.em
# with input from cbba_interfaces:msg/CBBAResult.idl
# generated code does not contain a copyright notice


# Import statements for member types

# Member 'pi'
import array  # noqa: E402, I100

import builtins  # noqa: E402, I100

import rosidl_parser.definition  # noqa: E402, I100


class Metaclass_CBBAResult(type):
    """Metaclass of message 'CBBAResult'."""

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
                'cbba_interfaces.msg.CBBAResult')
            logger.debug(
                'Failed to import needed modules for type support:\n' +
                traceback.format_exc())
        else:
            cls._CREATE_ROS_MESSAGE = module.create_ros_message_msg__msg__cbba_result
            cls._CONVERT_FROM_PY = module.convert_from_py_msg__msg__cbba_result
            cls._CONVERT_TO_PY = module.convert_to_py_msg__msg__cbba_result
            cls._TYPE_SUPPORT = module.type_support_msg__msg__cbba_result
            cls._DESTROY_ROS_MESSAGE = module.destroy_ros_message_msg__msg__cbba_result

            from cbba_interfaces.msg import CBBATaskBid
            if CBBATaskBid.__class__._TYPE_SUPPORT is None:
                CBBATaskBid.__class__.__import_type_support__()

    @classmethod
    def __prepare__(cls, name, bases, **kwargs):
        # list constant names here so that they appear in the help text of
        # the message class under "Data and other attributes defined here:"
        # as well as populate each message instance
        return {
        }


class CBBAResult(metaclass=Metaclass_CBBAResult):
    """Message class 'CBBAResult'."""

    __slots__ = [
        '_agent_id',
        '_is_converge',
        '_task_bid_list',
        '_pi',
    ]

    _fields_and_field_types = {
        'agent_id': 'int32',
        'is_converge': 'boolean',
        'task_bid_list': 'sequence<cbba_interfaces/CBBATaskBid>',
        'pi': 'sequence<int32>',
    }

    SLOT_TYPES = (
        rosidl_parser.definition.BasicType('int32'),  # noqa: E501
        rosidl_parser.definition.BasicType('boolean'),  # noqa: E501
        rosidl_parser.definition.UnboundedSequence(rosidl_parser.definition.NamespacedType(['cbba_interfaces', 'msg'], 'CBBATaskBid')),  # noqa: E501
        rosidl_parser.definition.UnboundedSequence(rosidl_parser.definition.BasicType('int32')),  # noqa: E501
    )

    def __init__(self, **kwargs):
        assert all('_' + key in self.__slots__ for key in kwargs.keys()), \
            'Invalid arguments passed to constructor: %s' % \
            ', '.join(sorted(k for k in kwargs.keys() if '_' + k not in self.__slots__))
        self.agent_id = kwargs.get('agent_id', int())
        self.is_converge = kwargs.get('is_converge', bool())
        self.task_bid_list = kwargs.get('task_bid_list', [])
        self.pi = array.array('i', kwargs.get('pi', []))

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
        if self.agent_id != other.agent_id:
            return False
        if self.is_converge != other.is_converge:
            return False
        if self.task_bid_list != other.task_bid_list:
            return False
        if self.pi != other.pi:
            return False
        return True

    @classmethod
    def get_fields_and_field_types(cls):
        from copy import copy
        return copy(cls._fields_and_field_types)

    @builtins.property
    def agent_id(self):
        """Message field 'agent_id'."""
        return self._agent_id

    @agent_id.setter
    def agent_id(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'agent_id' field must be of type 'int'"
            assert value >= -2147483648 and value < 2147483648, \
                "The 'agent_id' field must be an integer in [-2147483648, 2147483647]"
        self._agent_id = value

    @builtins.property
    def is_converge(self):
        """Message field 'is_converge'."""
        return self._is_converge

    @is_converge.setter
    def is_converge(self, value):
        if __debug__:
            assert \
                isinstance(value, bool), \
                "The 'is_converge' field must be of type 'bool'"
        self._is_converge = value

    @builtins.property
    def task_bid_list(self):
        """Message field 'task_bid_list'."""
        return self._task_bid_list

    @task_bid_list.setter
    def task_bid_list(self, value):
        if __debug__:
            from cbba_interfaces.msg import CBBATaskBid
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
                 all(isinstance(v, CBBATaskBid) for v in value) and
                 True), \
                "The 'task_bid_list' field must be a set or sequence and each value of type 'CBBATaskBid'"
        self._task_bid_list = value

    @builtins.property
    def pi(self):
        """Message field 'pi'."""
        return self._pi

    @pi.setter
    def pi(self, value):
        if isinstance(value, array.array):
            assert value.typecode == 'i', \
                "The 'pi' array.array() must have the type code of 'i'"
            self._pi = value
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
                "The 'pi' field must be a set or sequence and each value of type 'int' and each integer in [-2147483648, 2147483647]"
        self._pi = array.array('i', value)
