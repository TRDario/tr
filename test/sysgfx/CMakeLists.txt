add_executable(
	sysgfx_test
	clipboard.cpp
	file_dialog.cpp
	keyboard.cpp
    logger.cpp
	pixel_format.cpp
)
tr_target_template(sysgfx_test)
target_link_libraries(sysgfx_test PUBLIC GTest::gtest_main)
gtest_discover_tests(sysgfx_test)