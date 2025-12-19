enable_testing()

find_package(GTest REQUIRED)

add_executable(runTests
    test_npc.cpp
    ../npc.cpp
    ../factory.cpp
)

target_include_directories(runTests PRIVATE ..)

target_link_libraries(runTests
    GTest::gtest
    GTest::gtest_main
    Threads::Threads
)

add_test(NAME DungeonTests COMMAND runTests)
