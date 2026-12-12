get_filename_component(_TEST_NAME ${CMAKE_CURRENT_LIST_DIR} NAME)
add_executable(${_TEST_NAME}_tests ${_TEST_NAME}_tests_main.cpp)
# Reads the shipped web bundles straight from the source tree (#29).
target_compile_definitions(${_TEST_NAME}_tests PRIVATE WEB_RESOURCES_DIR=R"\(${PROJECT_SOURCE_DIR}/resources/web\)")
target_compile_features(${_TEST_NAME}_tests PRIVATE cxx_std_17)
target_link_libraries(${_TEST_NAME}_tests test_common)
add_test(${_TEST_NAME}_tests ${_TEST_NAME}_tests ${CATCH_EXTRA_ARGS})
