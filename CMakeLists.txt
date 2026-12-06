cmake_minimum_required(VERSION 3.16)
project(FoldingFan LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)

set(FAN_VENDOR_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../GLFWTem/vendor")
add_subdirectory("${FAN_VENDOR_DIR}/glfw" "${CMAKE_CURRENT_BINARY_DIR}/glfw")
add_subdirectory("${FAN_VENDOR_DIR}/glad" "${CMAKE_CURRENT_BINARY_DIR}/glad")
add_subdirectory("${FAN_VENDOR_DIR}/glm" "${CMAKE_CURRENT_BINARY_DIR}/glm")

file(GLOB_RECURSE PROJECT_SOURCES CONFIGURE_DEPENDS
	"${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/src/*.c")
file(GLOB_RECURSE PROJECT_HEADERS CONFIGURE_DEPENDS
	"${CMAKE_CURRENT_SOURCE_DIR}/headers/*.h"
	"${CMAKE_CURRENT_SOURCE_DIR}/headers/*.hpp")

add_executable(${PROJECT_NAME} ${PROJECT_SOURCES} ${PROJECT_HEADERS})
target_include_directories(${PROJECT_NAME} PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/headers")

file(GLOB_RECURSE PROJECT_RESOURCES CONFIGURE_DEPENDS
	"${CMAKE_CURRENT_SOURCE_DIR}/resources/*")
set(COPIED_RESOURCES "")
foreach(resource IN LISTS PROJECT_RESOURCES)
	if(IS_DIRECTORY "${resource}")
		continue()
	endif()
	file(RELATIVE_PATH resource_relative
		"${CMAKE_CURRENT_SOURCE_DIR}/resources" "${resource}")
	set(resource_output "${CMAKE_CURRENT_BINARY_DIR}/resources/${resource_relative}")
	add_custom_command(
		OUTPUT "${resource_output}"
		COMMAND ${CMAKE_COMMAND} -E copy_if_different "${resource}" "${resource_output}"
		DEPENDS "${resource}"
		COMMENT "Copying resource ${resource_relative}"
		VERBATIM)
	list(APPEND COPIED_RESOURCES "${resource_output}")
endforeach()
add_custom_target(${PROJECT_NAME}_resources ALL DEPENDS ${COPIED_RESOURCES})
add_dependencies(${PROJECT_NAME} ${PROJECT_NAME}_resources)

target_link_libraries(${PROJECT_NAME} PRIVATE glfw glad glm)
