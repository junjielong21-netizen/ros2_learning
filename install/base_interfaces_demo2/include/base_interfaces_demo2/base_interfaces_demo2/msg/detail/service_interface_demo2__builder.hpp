// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from base_interfaces_demo2:msg/ServiceInterfaceDemo2.idl
// generated code does not contain a copyright notice

#ifndef BASE_INTERFACES_DEMO2__MSG__DETAIL__SERVICE_INTERFACE_DEMO2__BUILDER_HPP_
#define BASE_INTERFACES_DEMO2__MSG__DETAIL__SERVICE_INTERFACE_DEMO2__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "base_interfaces_demo2/msg/detail/service_interface_demo2__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace base_interfaces_demo2
{

namespace msg
{

namespace builder
{

class Init_ServiceInterfaceDemo2_result
{
public:
  explicit Init_ServiceInterfaceDemo2_result(::base_interfaces_demo2::msg::ServiceInterfaceDemo2 & msg)
  : msg_(msg)
  {}
  ::base_interfaces_demo2::msg::ServiceInterfaceDemo2 result(::base_interfaces_demo2::msg::ServiceInterfaceDemo2::_result_type arg)
  {
    msg_.result = std::move(arg);
    return std::move(msg_);
  }

private:
  ::base_interfaces_demo2::msg::ServiceInterfaceDemo2 msg_;
};

class Init_ServiceInterfaceDemo2_num2
{
public:
  explicit Init_ServiceInterfaceDemo2_num2(::base_interfaces_demo2::msg::ServiceInterfaceDemo2 & msg)
  : msg_(msg)
  {}
  Init_ServiceInterfaceDemo2_result num2(::base_interfaces_demo2::msg::ServiceInterfaceDemo2::_num2_type arg)
  {
    msg_.num2 = std::move(arg);
    return Init_ServiceInterfaceDemo2_result(msg_);
  }

private:
  ::base_interfaces_demo2::msg::ServiceInterfaceDemo2 msg_;
};

class Init_ServiceInterfaceDemo2_num1
{
public:
  Init_ServiceInterfaceDemo2_num1()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_ServiceInterfaceDemo2_num2 num1(::base_interfaces_demo2::msg::ServiceInterfaceDemo2::_num1_type arg)
  {
    msg_.num1 = std::move(arg);
    return Init_ServiceInterfaceDemo2_num2(msg_);
  }

private:
  ::base_interfaces_demo2::msg::ServiceInterfaceDemo2 msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::base_interfaces_demo2::msg::ServiceInterfaceDemo2>()
{
  return base_interfaces_demo2::msg::builder::Init_ServiceInterfaceDemo2_num1();
}

}  // namespace base_interfaces_demo2

#endif  // BASE_INTERFACES_DEMO2__MSG__DETAIL__SERVICE_INTERFACE_DEMO2__BUILDER_HPP_
