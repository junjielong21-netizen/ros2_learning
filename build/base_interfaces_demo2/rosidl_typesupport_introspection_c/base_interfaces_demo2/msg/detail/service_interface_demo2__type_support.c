// generated from rosidl_typesupport_introspection_c/resource/idl__type_support.c.em
// with input from base_interfaces_demo2:msg/ServiceInterfaceDemo2.idl
// generated code does not contain a copyright notice

#include <stddef.h>
#include "base_interfaces_demo2/msg/detail/service_interface_demo2__rosidl_typesupport_introspection_c.h"
#include "base_interfaces_demo2/msg/rosidl_typesupport_introspection_c__visibility_control.h"
#include "rosidl_typesupport_introspection_c/field_types.h"
#include "rosidl_typesupport_introspection_c/identifier.h"
#include "rosidl_typesupport_introspection_c/message_introspection.h"
#include "base_interfaces_demo2/msg/detail/service_interface_demo2__functions.h"
#include "base_interfaces_demo2/msg/detail/service_interface_demo2__struct.h"


#ifdef __cplusplus
extern "C"
{
#endif

void base_interfaces_demo2__msg__ServiceInterfaceDemo2__rosidl_typesupport_introspection_c__ServiceInterfaceDemo2_init_function(
  void * message_memory, enum rosidl_runtime_c__message_initialization _init)
{
  // TODO(karsten1987): initializers are not yet implemented for typesupport c
  // see https://github.com/ros2/ros2/issues/397
  (void) _init;
  base_interfaces_demo2__msg__ServiceInterfaceDemo2__init(message_memory);
}

void base_interfaces_demo2__msg__ServiceInterfaceDemo2__rosidl_typesupport_introspection_c__ServiceInterfaceDemo2_fini_function(void * message_memory)
{
  base_interfaces_demo2__msg__ServiceInterfaceDemo2__fini(message_memory);
}

static rosidl_typesupport_introspection_c__MessageMember base_interfaces_demo2__msg__ServiceInterfaceDemo2__rosidl_typesupport_introspection_c__ServiceInterfaceDemo2_message_member_array[3] = {
  {
    "num1",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_INT64,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(base_interfaces_demo2__msg__ServiceInterfaceDemo2, num1),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "num2",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_INT64,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(base_interfaces_demo2__msg__ServiceInterfaceDemo2, num2),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "result",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_INT64,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(base_interfaces_demo2__msg__ServiceInterfaceDemo2, result),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  }
};

static const rosidl_typesupport_introspection_c__MessageMembers base_interfaces_demo2__msg__ServiceInterfaceDemo2__rosidl_typesupport_introspection_c__ServiceInterfaceDemo2_message_members = {
  "base_interfaces_demo2__msg",  // message namespace
  "ServiceInterfaceDemo2",  // message name
  3,  // number of fields
  sizeof(base_interfaces_demo2__msg__ServiceInterfaceDemo2),
  base_interfaces_demo2__msg__ServiceInterfaceDemo2__rosidl_typesupport_introspection_c__ServiceInterfaceDemo2_message_member_array,  // message members
  base_interfaces_demo2__msg__ServiceInterfaceDemo2__rosidl_typesupport_introspection_c__ServiceInterfaceDemo2_init_function,  // function to initialize message memory (memory has to be allocated)
  base_interfaces_demo2__msg__ServiceInterfaceDemo2__rosidl_typesupport_introspection_c__ServiceInterfaceDemo2_fini_function  // function to terminate message instance (will not free memory)
};

// this is not const since it must be initialized on first access
// since C does not allow non-integral compile-time constants
static rosidl_message_type_support_t base_interfaces_demo2__msg__ServiceInterfaceDemo2__rosidl_typesupport_introspection_c__ServiceInterfaceDemo2_message_type_support_handle = {
  0,
  &base_interfaces_demo2__msg__ServiceInterfaceDemo2__rosidl_typesupport_introspection_c__ServiceInterfaceDemo2_message_members,
  get_message_typesupport_handle_function,
};

ROSIDL_TYPESUPPORT_INTROSPECTION_C_EXPORT_base_interfaces_demo2
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, base_interfaces_demo2, msg, ServiceInterfaceDemo2)() {
  if (!base_interfaces_demo2__msg__ServiceInterfaceDemo2__rosidl_typesupport_introspection_c__ServiceInterfaceDemo2_message_type_support_handle.typesupport_identifier) {
    base_interfaces_demo2__msg__ServiceInterfaceDemo2__rosidl_typesupport_introspection_c__ServiceInterfaceDemo2_message_type_support_handle.typesupport_identifier =
      rosidl_typesupport_introspection_c__identifier;
  }
  return &base_interfaces_demo2__msg__ServiceInterfaceDemo2__rosidl_typesupport_introspection_c__ServiceInterfaceDemo2_message_type_support_handle;
}
#ifdef __cplusplus
}
#endif
