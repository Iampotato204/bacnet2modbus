#----------------------------------------------------------------
# Generated CMake target import file for configuration "Debug".
#----------------------------------------------------------------

# Commands may need to know the format version.
set(CMAKE_IMPORT_FILE_VERSION 1)

# Import target "bacnet-stack::bacnet-stack" for configuration "Debug"
set_property(TARGET bacnet-stack::bacnet-stack APPEND PROPERTY IMPORTED_CONFIGURATIONS DEBUG)
set_target_properties(bacnet-stack::bacnet-stack PROPERTIES
  IMPORTED_LINK_INTERFACE_LANGUAGES_DEBUG "C"
  IMPORTED_LOCATION_DEBUG "${_IMPORT_PREFIX}/lib/libbacnet-stack.a"
  )

list(APPEND _IMPORT_CHECK_TARGETS bacnet-stack::bacnet-stack )
list(APPEND _IMPORT_CHECK_FILES_FOR_bacnet-stack::bacnet-stack "${_IMPORT_PREFIX}/lib/libbacnet-stack.a" )

# Commands beyond this point should not need to know the version.
set(CMAKE_IMPORT_FILE_VERSION)
