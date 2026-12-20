set(target sample_${PROJECT_NAME})
file(GLOB srcs "*.cpp")
add_executable(${target} ${srcs})
