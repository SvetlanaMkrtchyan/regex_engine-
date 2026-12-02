cmake_minimum_required(VERSION 3.16)

project(RegexEngine VERSION 1.0 DESCRIPTION "Educational Regex Engine" LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
    add_compile_options(/W4 /utf-8)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

set(REGEX_ENGINE_SOURCES
    src/Token.cpp
    src/Lexer.cpp
    src/AST.cpp
    src/ASTFactory.cpp
    src/Parser.cpp
    src/RegexAnalyzer.cpp
    src/RegexMatcher.cpp
    src/RegexEngine.cpp
)

add_library(regex_engine STATIC ${REGEX_ENGINE_SOURCES})
target_include_directories(regex_engine PUBLIC ${CMAKE_SOURCE_DIR}/include)

add_executable(regex_engine_app src/main.cpp)
target_link_libraries(regex_engine_app PRIVATE regex_engine)

add_executable(regex_engine_tests tests/test_regex_engine.cpp)
target_link_libraries(regex_engine_tests PRIVATE regex_engine)

enable_testing()
add_test(NAME RegexEngineTests COMMAND regex_engine_tests)

# Qt GUI is optional so the console app and tests still build without Qt.
set(CMAKE_AUTOMOC ON)
find_package(Qt6 QUIET COMPONENTS Widgets Sql)

if(Qt6_FOUND)
    add_executable(regex_engine_gui
        src/gui/main_qt.cpp
        src/gui/MainWindow.cpp
        src/gui/HistoryDatabase.cpp
        include/MainWindow.h
    )
    target_link_libraries(regex_engine_gui PRIVATE regex_engine Qt6::Widgets Qt6::Sql)
    message(STATUS "Qt 6 found — GUI target regex_engine_gui is enabled")
else()
    message(STATUS "Qt 6 not found — skipping GUI. Console and tests will still build.")
endif()
