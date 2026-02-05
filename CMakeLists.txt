cmake_minimum_required(VERSION 4.1)
project(cursed_interview_answers C)

set(CMAKE_C_STANDARD 99)

add_executable(cursed_interview_answers
        main.c
)

# Headers live next to main.c
target_include_directories(cursed_interview_answers PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}}/include)

