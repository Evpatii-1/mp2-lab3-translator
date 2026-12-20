set(target ${PROJECT_NAME})
file(GLOB hdrs "*.h*")
add_custom_target(${target} SOURCES ${hdrs})
