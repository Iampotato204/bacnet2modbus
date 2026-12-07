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
set(BACNET_FOLDER "bacnet-stack-master")
file(GLOB_RECURSE BACNET_LIB_C CONFIGURE_DEPENDS
	"${BACNET_FOLDER}/src/bacnet/*.c"
)
file(GLOB_RECURSE bacnet_headers CONFIGURE_DEPENDS
	"${BACNET_FOLDER}/src/*.h"
	"${BACNET_FOLDER}/src/bacnet/*.h"
)
set(gcovr OFF)
if(${gcovr})
	add_compile_options("--coverage")
	# add_compile_options(-fprofile-arcs -ftest-coverage -fPIC -O0)
	# add_definitions("-DCOMPILER_ARGS"="-fprofile-arcs -ftest-coverage -fPIC -O0")
	add_executable(serv "bacnet-stack-master/apps/server/main.c" ${bacnet_headers})
	target_include_directories(serv PUBLIC ${BACNET_FOLDER})
	target_include_directories(serv PUBLIC "${BACNET_FOLDER}/src")
	# set_target_properties(serv PROPERTIES LINKER_LANGUAGE CXX)
	# target_link_libraries(serv gcov)
	
else()
	add_library(libtranslator STATIC ${src}/translator_lib.cpp)
	# target_include_directories(libtranslator PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/bacnet-stack-master/src")

	add_executable(bacnet2modbus ${src}/bacnet_accept.cpp)
	target_include_directories(bacnet2modbus PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/bacnet-stack-master/src")
	# ADD_LIBRARY(libbacnet)
	# target_link_libraries(libbacnet,"libbacnet-stack.a")
	# target_link_libraries(bacnet2modbus libbacnet)
	# message(CMAKE_CURRENT_SOURCE_DIR=${CMAKE_CURRENT_SOURCE_DIR})
	# message("${CMAKE_CURRENT_SOURCE_DIR}/bacnet-stack-master/libbacnet-stack.a")
	target_link_libraries(bacnet2modbus PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/bacnet-stack-master/libbacnet-stack.a")
	target_link_libraries(bacnet2modbus PRIVATE libtranslator)
	# target_link_libraries(bacnet2modbus PRIVATE "bacnet-stack-master/libbacnet-stack.a")
	# target_link_libraries(bacnet2modbus gcov)
endif()

