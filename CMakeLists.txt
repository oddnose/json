cmake_minimum_required(VERSION 3.10.0)
project(oddnose_json VERSION 1.0.0 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 23)

set(SOURCE_FILES
	src/parser.cpp
	src/lexer.cpp
)

set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -g")
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
add_library(oddnose_json ${SOURCE_FILES})
target_include_directories(oddnose_json PRIVATE src)
target_include_directories(oddnose_json PRIVATE include)

install(
	TARGETS oddnose_json
	LIBRARY DESTINATION lib
	ARCHIVE DESTINATION lib
)
install(
	DIRECTORY include/
	DESTINATION include
)

enable_testing()
add_subdirectory(test)
