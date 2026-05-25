#[cfg(feature = "serde")]
use serde::{Deserialize, Serialize};


#[link(name = "base_interfaces_demo2__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__base_interfaces_demo2__msg__ServiceInterfaceDemo2() -> *const std::ffi::c_void;
}

#[link(name = "base_interfaces_demo2__rosidl_generator_c")]
extern "C" {
    fn base_interfaces_demo2__msg__ServiceInterfaceDemo2__init(msg: *mut ServiceInterfaceDemo2) -> bool;
    fn base_interfaces_demo2__msg__ServiceInterfaceDemo2__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<ServiceInterfaceDemo2>, size: usize) -> bool;
    fn base_interfaces_demo2__msg__ServiceInterfaceDemo2__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<ServiceInterfaceDemo2>);
    fn base_interfaces_demo2__msg__ServiceInterfaceDemo2__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<ServiceInterfaceDemo2>, out_seq: *mut rosidl_runtime_rs::Sequence<ServiceInterfaceDemo2>) -> bool;
}

// Corresponds to base_interfaces_demo2__msg__ServiceInterfaceDemo2
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]


// This struct is not documented.
#[allow(missing_docs)]

#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct ServiceInterfaceDemo2 {

    // This member is not documented.
    #[allow(missing_docs)]
    pub num1: i64,


    // This member is not documented.
    #[allow(missing_docs)]
    pub num2: i64,


    // This member is not documented.
    #[allow(missing_docs)]
    pub result: i64,

}



impl Default for ServiceInterfaceDemo2 {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !base_interfaces_demo2__msg__ServiceInterfaceDemo2__init(&mut msg as *mut _) {
        panic!("Call to base_interfaces_demo2__msg__ServiceInterfaceDemo2__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for ServiceInterfaceDemo2 {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { base_interfaces_demo2__msg__ServiceInterfaceDemo2__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { base_interfaces_demo2__msg__ServiceInterfaceDemo2__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { base_interfaces_demo2__msg__ServiceInterfaceDemo2__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for ServiceInterfaceDemo2 {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for ServiceInterfaceDemo2 where Self: Sized {
  const TYPE_NAME: &'static str = "base_interfaces_demo2/msg/ServiceInterfaceDemo2";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__base_interfaces_demo2__msg__ServiceInterfaceDemo2() }
  }
}


