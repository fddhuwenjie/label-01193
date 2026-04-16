cmake_minimum_required(VERSION 3.10)
project(equivalence_relation VERSION 2.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 头文件目录
include_directories(${CMAKE_SOURCE_DIR}/include)

# 业务逻辑源文件（不含 main.cpp，供测试复用）
set(LIB_SOURCES
    src/logger.cpp
    src/input_validator.cpp
    src/input_reader.cpp
    src/relation_properties.cpp
    src/closure.cpp
    src/partition.cpp
    src/equivalence_relation.cpp
    src/bell_number.cpp
    src/file_io.cpp
    src/cli_parser.cpp
)

# 主程序可执行文件
add_executable(equivalence src/main.cpp ${LIB_SOURCES})

# 安装
install(TARGETS equivalence DESTINATION bin)

# ---- 单元测试 ----
enable_testing()

add_executable(test_equivalence tests/test_main.cpp ${LIB_SOURCES})

add_test(NAME unit_tests COMMAND test_equivalence)
