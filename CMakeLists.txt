cmake_minimum_required(VERSION 4.0)
project(mini_project_c_2 C)

set(CMAKE_C_STANDARD 11)

add_executable(mini_project_c_2 
	main.c
        main.h
        utils.c
        utils.h)
        
target_link_libraries(mini_project_c_2 m)
