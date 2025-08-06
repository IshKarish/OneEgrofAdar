cmake_minimum_required(VERSION 3.31)
project(OneEgrofAdar)

set(CMAKE_CXX_STANDARD 20)

add_executable(OneEgrofAdar main.cpp
        Resources
        Classes/Character.h
        Classes/Character.cpp
        Classes/Item.h
        Classes/Item.cpp
        Classes/Map.h
        Classes/Map.cpp
        Classes/Characters/BaseCharacter.h
        Classes/Characters/BaseCharacter.cpp
        Classes/Characters/Player.cpp
        Classes/Characters/Player.h
)

find_package(raylib CONFIG REQUIRED)
target_link_libraries(OneEgrofAdar PRIVATE raylib)