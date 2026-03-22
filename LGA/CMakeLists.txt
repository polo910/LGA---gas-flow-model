cmake_minimum_required(VERSION 3.30)
project(LGA)

set(CMAKE_CXX_STANDARD 20)

# Ścieżka do SDL2
set(SDL2_DIR "C:/Libraries/SDL2-2.28.5")

# Dodaj ścieżki include i lib
include_directories(${SDL2_DIR}/include)
link_directories(${SDL2_DIR}/lib/x64)

# Twój plik źródłowy
add_executable(LGA main.cpp)

# Linkowanie SDL2
target_link_libraries(LGA SDL2 SDL2main)

# Automatyczne kopiowanie SDL2.dll do folderu z exe
add_custom_command(TARGET LGA POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${SDL2_DIR}/lib/x64/SDL2.dll"
        $<TARGET_FILE_DIR:LGA>
)
