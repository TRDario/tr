add_executable(
	sysgfx_test
	bitmap.cpp
	clipboard.cpp
	file_dialog.cpp
	keyboard.cpp
    logger.cpp
	pixel_format.cpp
	pixel_iterator.cpp
	pixel_proxy.cpp
	sub_bitmap.cpp
)
tr_target_template(sysgfx_test)
target_link_libraries(sysgfx_test PUBLIC GTest::gtest_main)
gtest_discover_tests(sysgfx_test)