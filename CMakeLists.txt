cmake_minimum_required(VERSION 3.12)
project(bacnet2modbus
  DESCRIPTION
    "Software gateway"
  LANGUAGES
    C CXX
)
#bacnet_lib_files
# file(GLOB_RECURSE SOURCE_C ${BACNET_FOLDER}/ *.c)
# file(GLOB_RECURSE SOURCE_H ${BACNET_FOLDER}/ *.h)
# file(GLOB_RECURSE SOURCE_CPP ${BACNET_FOLDER}/ *.cpp)
# file(GLOB_RECURSE SOURCE_HPP ${BACNET_FOLDER}/ *.hpp)

set(src "src")
set(obj_handlers "${src}/bacnet_object_handlers")
set(req_handlers "${src}/bacnet_request_handlers")
#file(GLOB_RECURSE headers "${src}/*.hpp")
set(headers
    "komihash-main/komihash.h"
    ${obj_handlers}/bacnet_device.hpp
    ${obj_handlers}/bacnet_analog_input.hpp
    ${src}/bacnet_handlers.hpp
    ${src}/translator_helper_lib.hpp
    ${src}/modbus_mapping.hpp
)
set(BACNET_FOLDER "bacnet-stack-master")
file(GLOB_RECURSE BACNET_LIB_C CONFIGURE_DEPENDS
	"${BACNET_FOLDER}/src/bacnet/*.c"
)
file(GLOB_RECURSE bacnet_headers CONFIGURE_DEPENDS
	"${BACNET_FOLDER}/src/*.h"
	"${BACNET_FOLDER}/src/bacnet/*.h"
)
set(gcovr_test OFF)
if(${gcovr_test})
	add_compile_options("--coverage")
        # add_compile_options(-fprofile-arcs -ftest-coverage -fPIC -O0)
        # add_compile_options(-O3)
        # add_definitions("-DCOMPILER_ARGS"="-fprofile-arcs -ftest-coverage -fPIC -O0")
        # add_definitions("-DCOMPILER_ARGS"="-O3")
	add_executable(serv "bacnet-stack-master/apps/server/main.c" ${bacnet_headers})
	target_include_directories(serv PUBLIC ${BACNET_FOLDER})
	target_include_directories(serv PUBLIC "${BACNET_FOLDER}/src")
        # set_target_properties(serv PROPERTIES LINKER_LANGUAGE CXX)
        # target_link_libraries(serv gcov)
	
else()
        add_library(libtranslator STATIC
            ${headers}
            ${req_handlers}/read_property.cpp
            ${req_handlers}/read_property_multiple.cpp
            ${src}/bacnet_handlers.cpp
            ${src}/modbus_mapping.cpp
            ${src}/translator_helper_lib.cpp
        )
        target_include_directories(
            libtranslator PRIVATE
            "${CMAKE_CURRENT_SOURCE_DIR}/bacnet-stack-master/src"
            "${CMAKE_CURRENT_SOURCE_DIR}/komihash-main"
            ${src}
#            ${obj_handlers}
        )

        add_executable(bacnet2modbus
            ${headers}
            ${obj_handlers}/bacnet_device.cpp
            ${obj_handlers}/bacnet_analog_input.cpp
            ${src}/bacnet_accept.cpp
        )

        target_include_directories(bacnet2modbus PRIVATE
            "${CMAKE_CURRENT_SOURCE_DIR}/bacnet-stack-master/src"
            "${CMAKE_CURRENT_SOURCE_DIR}/komihash-main"
        )
	# ADD_LIBRARY(libbacnet)
	# target_link_libraries(libbacnet,"libbacnet-stack.a")
	# target_link_libraries(bacnet2modbus libbacnet)
	# message(CMAKE_CURRENT_SOURCE_DIR=${CMAKE_CURRENT_SOURCE_DIR})
	# message("${CMAKE_CURRENT_SOURCE_DIR}/bacnet-stack-master/libbacnet-stack.a")
        target_link_libraries(libtranslator PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/bacnet-stack-master/libbacnet-stack.a")
	target_link_libraries(bacnet2modbus PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/bacnet-stack-master/libbacnet-stack.a")
	target_link_libraries(bacnet2modbus PRIVATE libtranslator)
	# target_link_libraries(bacnet2modbus PRIVATE "bacnet-stack-master/libbacnet-stack.a")
	# target_link_libraries(bacnet2modbus gcov)
endif()

