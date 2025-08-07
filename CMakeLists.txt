cmake_minimum_required(VERSION 3.31)
project(OneEgrofAdar)

set(CMAKE_CXX_STANDARD 20)

add_executable(OneEgrofAdar main.cpp
        Resources
        Classes/Item.h
        Classes/Item.cpp
        Classes/Map.h
        Classes/Map.cpp
        Classes/Characters/BaseCharacter.h
        Classes/Characters/BaseCharacter.cpp
        Classes/Characters/ChildCharacters/Player.h
        Classes/Characters/ChildCharacters/Player.cpp
        Classes/Characters/ChildCharacters/Enemy.h
        Classes/Characters/ChildCharacters/Enemy.cpp
        Classes/Components/HealthComponent.h
        Classes/Components/HealthComponent.cpp
)

find_package(raylib CONFIG REQUIRED)
target_link_libraries(OneEgrofAdar PRIVATE raylib)