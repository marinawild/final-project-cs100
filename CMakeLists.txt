CMAKE_MINIMUM_REQUIRED(VERSION 3.2)

PROJECT(MovieRecommender)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/bin")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/lib")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/lib")

ADD_EXECUTABLE(main
    src/main.cpp
    src/Date.cpp
    src/main.cpp
    src/movieList.cpp
    src/movieManager.cpp
    src/MovieSort.cpp
    src/user.cpp
)

INCLUDE_DIRECTORIES(header)

ADD_SUBDIRECTORY(test)
