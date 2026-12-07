add_executable(advent
    three.cpp
)

target_link_libraries(advent PRIVATE common bcrypt)
target_link_options(advent PRIVATE -static)

add_custom_command(
	TARGET advent POST_BUILD
	COMMAND ${CMAKE_COMMAND} -E copy_directory 
	${CMAKE_CURRENT_SOURCE_DIR}/resources 
	$<TARGET_FILE_DIR:advent>/resources
)

target_compile_definitions(advent PRIVATE
    SOURCE_RES_DIR="${CMAKE_CURRENT_SOURCE_DIR}/resources")
