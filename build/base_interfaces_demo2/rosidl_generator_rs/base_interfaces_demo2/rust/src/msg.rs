#[cfg(feature = "serde")]
use serde::{Deserialize, Serialize};



// Corresponds to base_interfaces_demo2__msg__ServiceInterfaceDemo2

// This struct is not documented.
#[allow(missing_docs)]

#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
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
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::msg::rmw::ServiceInterfaceDemo2::default())
  }
}

impl rosidl_runtime_rs::Message for ServiceInterfaceDemo2 {
  type RmwMsg = super::msg::rmw::ServiceInterfaceDemo2;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        num1: msg.num1,
        num2: msg.num2,
        result: msg.result,
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
      num1: msg.num1,
      num2: msg.num2,
      result: msg.result,
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      num1: msg.num1,
      num2: msg.num2,
      result: msg.result,
    }
  }
}


