#[cfg(feature = "serde")]
use serde::{Deserialize, Serialize};



#[link(name = "course_interfaces__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__course_interfaces__srv__SetSpeed_Request() -> *const std::ffi::c_void;
}

#[link(name = "course_interfaces__rosidl_generator_c")]
extern "C" {
    fn course_interfaces__srv__SetSpeed_Request__init(msg: *mut SetSpeed_Request) -> bool;
    fn course_interfaces__srv__SetSpeed_Request__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<SetSpeed_Request>, size: usize) -> bool;
    fn course_interfaces__srv__SetSpeed_Request__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<SetSpeed_Request>);
    fn course_interfaces__srv__SetSpeed_Request__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<SetSpeed_Request>, out_seq: *mut rosidl_runtime_rs::Sequence<SetSpeed_Request>) -> bool;
}

// Corresponds to course_interfaces__srv__SetSpeed_Request
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]


// This struct is not documented.
#[allow(missing_docs)]

#[allow(non_camel_case_types)]
#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct SetSpeed_Request {

    // This member is not documented.
    #[allow(missing_docs)]
    pub target_speed: f64,

}



impl Default for SetSpeed_Request {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !course_interfaces__srv__SetSpeed_Request__init(&mut msg as *mut _) {
        panic!("Call to course_interfaces__srv__SetSpeed_Request__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for SetSpeed_Request {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { course_interfaces__srv__SetSpeed_Request__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { course_interfaces__srv__SetSpeed_Request__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { course_interfaces__srv__SetSpeed_Request__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for SetSpeed_Request {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for SetSpeed_Request where Self: Sized {
  const TYPE_NAME: &'static str = "course_interfaces/srv/SetSpeed_Request";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__course_interfaces__srv__SetSpeed_Request() }
  }
}


#[link(name = "course_interfaces__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__course_interfaces__srv__SetSpeed_Response() -> *const std::ffi::c_void;
}

#[link(name = "course_interfaces__rosidl_generator_c")]
extern "C" {
    fn course_interfaces__srv__SetSpeed_Response__init(msg: *mut SetSpeed_Response) -> bool;
    fn course_interfaces__srv__SetSpeed_Response__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<SetSpeed_Response>, size: usize) -> bool;
    fn course_interfaces__srv__SetSpeed_Response__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<SetSpeed_Response>);
    fn course_interfaces__srv__SetSpeed_Response__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<SetSpeed_Response>, out_seq: *mut rosidl_runtime_rs::Sequence<SetSpeed_Response>) -> bool;
}

// Corresponds to course_interfaces__srv__SetSpeed_Response
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]


// This struct is not documented.
#[allow(missing_docs)]

#[allow(non_camel_case_types)]
#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct SetSpeed_Response {

    // This member is not documented.
    #[allow(missing_docs)]
    pub success: bool,


    // This member is not documented.
    #[allow(missing_docs)]
    pub message: rosidl_runtime_rs::String,

}



impl Default for SetSpeed_Response {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !course_interfaces__srv__SetSpeed_Response__init(&mut msg as *mut _) {
        panic!("Call to course_interfaces__srv__SetSpeed_Response__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for SetSpeed_Response {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { course_interfaces__srv__SetSpeed_Response__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { course_interfaces__srv__SetSpeed_Response__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { course_interfaces__srv__SetSpeed_Response__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for SetSpeed_Response {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for SetSpeed_Response where Self: Sized {
  const TYPE_NAME: &'static str = "course_interfaces/srv/SetSpeed_Response";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__course_interfaces__srv__SetSpeed_Response() }
  }
}






#[link(name = "course_interfaces__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_service_type_support_handle__course_interfaces__srv__SetSpeed() -> *const std::ffi::c_void;
}

// Corresponds to course_interfaces__srv__SetSpeed
#[allow(missing_docs, non_camel_case_types)]
pub struct SetSpeed;

impl rosidl_runtime_rs::Service for SetSpeed {
    type Request = SetSpeed_Request;
    type Response = SetSpeed_Response;

    fn get_type_support() -> *const std::ffi::c_void {
        // SAFETY: No preconditions for this function.
        unsafe { rosidl_typesupport_c__get_service_type_support_handle__course_interfaces__srv__SetSpeed() }
    }
}


