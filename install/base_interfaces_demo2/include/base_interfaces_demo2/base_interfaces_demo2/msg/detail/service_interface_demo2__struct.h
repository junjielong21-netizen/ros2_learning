// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from base_interfaces_demo2:msg/ServiceInterfaceDemo2.idl
// generated code does not contain a copyright notice

#ifndef BASE_INTERFACES_DEMO2__MSG__DETAIL__SERVICE_INTERFACE_DEMO2__STRUCT_H_
#define BASE_INTERFACES_DEMO2__MSG__DETAIL__SERVICE_INTERFACE_DEMO2__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

/// Struct defined in msg/ServiceInterfaceDemo2 in the package base_interfaces_demo2.
typedef struct base_interfaces_demo2__msg__ServiceInterfaceDemo2
{
  int64_t num1;
  int64_t num2;
  int64_t result;
} base_interfaces_demo2__msg__ServiceInterfaceDemo2;

// Struct for a sequence of base_interfaces_demo2__msg__ServiceInterfaceDemo2.
typedef struct base_interfaces_demo2__msg__ServiceInterfaceDemo2__Sequence
{
  base_interfaces_demo2__msg__ServiceInterfaceDemo2 * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} base_interfaces_demo2__msg__ServiceInterfaceDemo2__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // BASE_INTERFACES_DEMO2__MSG__DETAIL__SERVICE_INTERFACE_DEMO2__STRUCT_H_
