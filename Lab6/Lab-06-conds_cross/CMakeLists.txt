cmake_minimum_required(VERSION 3.30)
project(Lab-06-conds_cross C)
add_executable(Lab-06-conds_cross
    Lab-06-conds_cross.c
    crossAPI.c
)

target_include_directories(Lab-06-conds_cross PRIVATE .)