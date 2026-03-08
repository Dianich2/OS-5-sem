cmake_minimum_required(VERSION 3.30)
project(Lab-06-bar_cross C)
add_executable(Lab-06-bar_cross
	Lab-06-bar_cross.c
	../Lab-06-conds_cross/crossAPI.c
)

target_include_directories(Lab-06-bar_cross PRIVATE ../Lab-06-conds_cross)