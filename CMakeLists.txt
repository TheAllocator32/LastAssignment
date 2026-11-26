cmake_minimum_required(VERSION 3.28)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(ENABLE_DEBUG_INFO ON CACHE BOOL "Enable debug infos in Release builds if wanted")
set(CMAKE_TOOLCHAIN_FILE "${CMAKE_SOURCE_DIR}/vcpkg/scripts/buildsystems/vcpkg.cmake" CACHE STRING "" FORCE)
include("${CMAKE_SOURCE_DIR}/src/orka/orka.compilehacks.cmake")

project(LastAssignment)

option(ORKA_HEADLESS "Build the networking/essentials-only headless runtime" OFF)
option(ORKA_ENABLE_AUDIO "Enable Orka Audio subsystem" ON)
option(ORKA_ENABLE_PHYSICS "Enable Orka Physics subsystem" ON)
option(ORKA_ENABLE_CRYPTO "Enable Orka Crypto subsystem" ON)
option(ORKA_ENABLE_NETWORKING "Enable Orka Networking subsystem" ON)
option(ORKA_ENABLE_LEVIATHAN "Enable Orka Leviathan subsystem" OFF)
option(ORKA_ENABLE_GUI "Enable Orka GUI subsystem" ON)
option(ORKA_ENABLE_GAMEPLAY "Enable Orka Gameplay subsystem" ON)
option(ORKA_ENABLE_SCRIPTING "Enable Orka scripting subsystem" ON)
option(ORKA_ENABLE_LUA "Enable Lua scripting backend" OFF)
option(ORKA_ENABLE_ANGELSCRIPT "Enable AngelScript scripting backend" ON)
option(ORKA_ENABLE_RENDERER_PBR "Enable Orka PBR materials" ON)
option(ORKA_ENABLE_RENDERER_SKINNING "Enable Orka Skinning / skeletons" ON)
option(ORKA_ENABLE_MESHOPT "Enable Orka Meshoptimizer decoding" ON)

file(GLOB_RECURSE SRC CONFIGURE_DEPENDS
    "src/*.cpp" "src/*.c"
)

if(ORKA_HEADLESS)
    list(FILTER SRC EXCLUDE REGEX "/src/(gameplay|guipages)/")
    list(FILTER SRC EXCLUDE REGEX "/src/orka/(3d|audio|gameplay|gui|input|physics|renderer|scripting|window)/")
    list(FILTER SRC EXCLUDE REGEX "/src/orka/primitives/(3d|audio|gui|physics|renderer)/")
    list(FILTER SRC EXCLUDE REGEX "/src/orka/utilities/(Dialogs|ImGuiTools)\.cpp$")
endif()

add_executable(LastAssignment ${SRC})

include("${CMAKE_SOURCE_DIR}/src/orka/orka.cmake")

target_include_directories(LastAssignment PRIVATE ${ORKA_INCLUDES})
target_link_libraries(LastAssignment PRIVATE ${ORKA_LIBS})
target_compile_definitions(LastAssignment PUBLIC ${ORKA_COMPILEFLAGS} )

if(TARGET orka_shader2code_renderer_shaders)
    add_dependencies(LastAssignment orka_shader2code_renderer_shaders)
endif()
