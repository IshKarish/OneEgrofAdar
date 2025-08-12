cmake_minimum_required(VERSION 3.31)
project(OneEgrofAdar)

set(CMAKE_CXX_STANDARD 20)

add_executable(OneEgrofAdar main.cpp
        Resources
        Classes/LevelStuff/Object.h
        Classes/LevelStuff/Object.cpp
        Classes/LevelStuff/Map.h
        Classes/LevelStuff/Map.cpp
        Classes/LevelStuff/Item.h
        Classes/LevelStuff/Item.cpp
        Classes/Characters/BaseCharacter.h
        Classes/Characters/BaseCharacter.cpp
        Classes/Characters/ChildCharacters/Player.h
        Classes/Characters/ChildCharacters/Player.cpp
        Classes/Characters/ChildCharacters/Enemy.h
        Classes/Characters/ChildCharacters/Enemy.cpp
        Classes/Components/HealthComponent.h
        Classes/Components/HealthComponent.cpp
        Classes/GameManagement/Game.h
        Classes/GameManagement/Game.cpp
        Classes/GameManagement/Config.h
        Classes/GameManagement/Config.cpp
        Classes/Utilities/Utilities.h
        Classes/Utilities/Utilities.cpp
        Classes/Utilities/FileUploader.h
        Classes/Utilities/FileUploader.cpp
        Classes/Utilities/EmailSender.h
        Classes/Utilities/EmailSender.cpp
        Classes/Utilities/AudioPlayer.h
        Classes/Utilities/AudioPlayer.cpp
)


find_package(raylib CONFIG REQUIRED)
target_link_libraries(OneEgrofAdar PRIVATE raylib)

find_package(CURL REQUIRED)
target_link_libraries(OneEgrofAdar PRIVATE CURL::libcurl)

target_link_libraries(OneEgrofAdar PRIVATE winmm)