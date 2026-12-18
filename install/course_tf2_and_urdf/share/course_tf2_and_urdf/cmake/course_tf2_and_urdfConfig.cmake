# generated from ament/cmake/core/templates/nameConfig.cmake.in

# prevent multiple inclusion
if(_course_tf2_and_urdf_CONFIG_INCLUDED)
  # ensure to keep the found flag the same
  if(NOT DEFINED course_tf2_and_urdf_FOUND)
    # explicitly set it to FALSE, otherwise CMake will set it to TRUE
    set(course_tf2_and_urdf_FOUND FALSE)
  elseif(NOT course_tf2_and_urdf_FOUND)
    # use separate condition to avoid uninitialized variable warning
    set(course_tf2_and_urdf_FOUND FALSE)
  endif()
  return()
endif()
set(_course_tf2_and_urdf_CONFIG_INCLUDED TRUE)

# output package information
if(NOT course_tf2_and_urdf_FIND_QUIETLY)
  message(STATUS "Found course_tf2_and_urdf: 0.0.1 (${course_tf2_and_urdf_DIR})")
endif()

# warn when using a deprecated package
if(NOT "" STREQUAL "")
  set(_msg "Package 'course_tf2_and_urdf' is deprecated")
  # append custom deprecation text if available
  if(NOT "" STREQUAL "TRUE")
    set(_msg "${_msg} ()")
  endif()
  # optionally quiet the deprecation message
  if(NOT ${course_tf2_and_urdf_DEPRECATED_QUIET})
    message(DEPRECATION "${_msg}")
  endif()
endif()

# flag package as ament-based to distinguish it after being find_package()-ed
set(course_tf2_and_urdf_FOUND_AMENT_PACKAGE TRUE)

# include all config extra files
set(_extras "")
foreach(_extra ${_extras})
  include("${course_tf2_and_urdf_DIR}/${_extra}")
endforeach()
