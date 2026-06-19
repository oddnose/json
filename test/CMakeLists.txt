include(FetchContent)
FetchContent_Declare(
	googletest
	GIT_REPOSITORY https://github.com/google/googletest.git
	GIT_TAG v1.17.0
)
FetchContent_MakeAvailable(googletest)

include_directories(${CMAKE_SOURCE_DIR}/src)
set(TEST_FILES
	src/parser_test.cpp
	src/lexer_test.cpp
)

add_executable(oddnose_json_test ${TEST_FILES})
target_link_libraries(
	oddnose_json_test PRIVATE
	GTest::gtest_main
	oddnose_json
)

target_include_directories(oddnose_json_test PRIVATE src)
target_include_directories(oddnose_json_test PRIVATE ${CMAKE_SOURCE_DIR}/src)

include(GoogleTest)
gtest_discover_tests(oddnose_json_test)
