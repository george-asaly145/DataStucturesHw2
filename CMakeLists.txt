cmake_minimum_required(VERSION 3.29)
project(DS_wet2_Winter_2026_01)

set(CMAKE_CXX_STANDARD 14)

include_directories(.)

add_executable(DS_wet2_Winter_2026_01
    Huntech26a2.cpp
    Huntech26a2.h
    main26a2.cpp
    wet2util.h
        AVL.h
        hash.h
        hunter.h
        squad.h
        union-find.h
)
