
# TODO 改成符合 CTest 规范的测试方式
set(CMAKE_CXX_STANDARD 23)
add_executable(cango_later_work_simple simple.cpp)
target_link_libraries(cango_later_work_simple PRIVATE cango::later_work)

