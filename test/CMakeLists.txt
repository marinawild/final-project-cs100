cmake_minimum_required(VERSION 3.20)
project(MovieTests)

ADD_SUBDIRECTORY(googletest)

include_directories(${CMAKE_SOURCE_DIR}/../header)
include_directories(${CMAKE_SOURCE_DIR}/../src)

ADD_EXECUTABLE(tests
    test.cpp
    sortingTests.cpp
    dateTests.cpp
    filterTests.cpp
    movieTests.cpp
    ../src/Date.cpp
    ../src/movieList.cpp
    ../src/movieManager.cpp
    ../src/MovieFilter.cpp
    ../src/MovieSort.cpp
    ../src/user.cpp
    ../src/Recommendation.cpp
)
target_link_libraries(tests gmock gtest gtest_main)
