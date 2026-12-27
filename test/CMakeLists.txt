set(target ${MP2_TESTS})
file(GLOB srcs "*.cpp")
add_executable(${target} ${srcs})
target_link_libraries(${target} gtest)
