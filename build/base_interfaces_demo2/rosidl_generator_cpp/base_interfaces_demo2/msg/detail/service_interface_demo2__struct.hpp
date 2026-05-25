// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from base_interfaces_demo2:msg/ServiceInterfaceDemo2.idl
// generated code does not contain a copyright notice

#ifndef BASE_INTERFACES_DEMO2__MSG__DETAIL__SERVICE_INTERFACE_DEMO2__STRUCT_HPP_
#define BASE_INTERFACES_DEMO2__MSG__DETAIL__SERVICE_INTERFACE_DEMO2__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


#ifndef _WIN32
# define DEPRECATED__base_interfaces_demo2__msg__ServiceInterfaceDemo2 __attribute__((deprecated))
#else
# define DEPRECATED__base_interfaces_demo2__msg__ServiceInterfaceDemo2 __declspec(deprecated)
#endif

namespace base_interfaces_demo2
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct ServiceInterfaceDemo2_
{
  using Type = ServiceInterfaceDemo2_<ContainerAllocator>;

  explicit ServiceInterfaceDemo2_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->num1 = 0ll;
      this->num2 = 0ll;
      this->result = 0ll;
    }
  }

  explicit ServiceInterfaceDemo2_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    (void)_alloc;
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->num1 = 0ll;
      this->num2 = 0ll;
      this->result = 0ll;
    }
  }

  // field types and members
  using _num1_type =
    int64_t;
  _num1_type num1;
  using _num2_type =
    int64_t;
  _num2_type num2;
  using _result_type =
    int64_t;
  _result_type result;

  // setters for named parameter idiom
  Type & set__num1(
    const int64_t & _arg)
  {
    this->num1 = _arg;
    return *this;
  }
  Type & set__num2(
    const int64_t & _arg)
  {
    this->num2 = _arg;
    return *this;
  }
  Type & set__result(
    const int64_t & _arg)
  {
    this->result = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    base_interfaces_demo2::msg::ServiceInterfaceDemo2_<ContainerAllocator> *;
  using ConstRawPtr =
    const base_interfaces_demo2::msg::ServiceInterfaceDemo2_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<base_interfaces_demo2::msg::ServiceInterfaceDemo2_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<base_interfaces_demo2::msg::ServiceInterfaceDemo2_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      base_interfaces_demo2::msg::ServiceInterfaceDemo2_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<base_interfaces_demo2::msg::ServiceInterfaceDemo2_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      base_interfaces_demo2::msg::ServiceInterfaceDemo2_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<base_interfaces_demo2::msg::ServiceInterfaceDemo2_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<base_interfaces_demo2::msg::ServiceInterfaceDemo2_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<base_interfaces_demo2::msg::ServiceInterfaceDemo2_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__base_interfaces_demo2__msg__ServiceInterfaceDemo2
    std::shared_ptr<base_interfaces_demo2::msg::ServiceInterfaceDemo2_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__base_interfaces_demo2__msg__ServiceInterfaceDemo2
    std::shared_ptr<base_interfaces_demo2::msg::ServiceInterfaceDemo2_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const ServiceInterfaceDemo2_ & other) const
  {
    if (this->num1 != other.num1) {
      return false;
    }
    if (this->num2 != other.num2) {
      return false;
    }
    if (this->result != other.result) {
      return false;
    }
    return true;
  }
  bool operator!=(const ServiceInterfaceDemo2_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct ServiceInterfaceDemo2_

// alias to use template instance with default allocator
using ServiceInterfaceDemo2 =
  base_interfaces_demo2::msg::ServiceInterfaceDemo2_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace base_interfaces_demo2

#endif  // BASE_INTERFACES_DEMO2__MSG__DETAIL__SERVICE_INTERFACE_DEMO2__STRUCT_HPP_
