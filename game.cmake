# Build settings only this game needs. CMakeLists.txt includes this file after
# it adds the `game` target.
#
# From the exe's PE header (`check.py probe` prints them): a GUI program
# (subsystem 2) with no ASLR (characteristics 0x103, DLL characteristics
# 0x8100). The game has no relocations either, but ours keep theirs for reccmp.
set_target_properties(game PROPERTIES WIN32_EXECUTABLE TRUE)
target_link_options(game PRIVATE /DYNAMICBASE:NO)

# The game compiled its .c files as C++: at /Od, C puts string literals in .data
# and C++ in .rdata, and the literals of task.c, enemy.c and eventdraw.c, all /Od,
# sit in .rdata (docs/STYLE.md).
set_source_files_properties(${GAME_SOURCES} PROPERTIES LANGUAGE CXX)

# The game's link folded every function of sg_sd.cpp into one that only returns 0, so the file has no address that picks
# its flags. That code has no frame, so /Od is out: it takes the flags of sg_maloc.c, another file of the same library.
set_source_files_properties(src/unplaced/sg_sd.cpp PROPERTIES COMPILE_OPTIONS "/O2;/Oy-;/GS")

# The shared declarations that every source file includes as "decls.h".
target_include_directories(game PRIVATE "${CMAKE_SOURCE_DIR}/src/include")

# The game takes its matrix functions from d3dx9_43.dll. That DLL's import library comes only with the DirectX SDK, so
# lib.exe makes one here. The object gives it the decorated stdcall names, the .def file the names in the DLL.
set(D3DX "${CMAKE_BINARY_DIR}/imports/d3dx9_43")
set(D3DX_STUBS "")
set(D3DX_NAMES "")
foreach(ENTRY IN ITEMS "D3DXMatrixMultiply:int, int, int" "D3DXMatrixInverse:int, int, int"
                       "D3DXMatrixPerspectiveFovLH:int, int, int, int, int" "D3DXVec4Transform:int, int, int")
    string(REPLACE ":" ";" ENTRY "${ENTRY}")
    list(GET ENTRY 0 NAME)
    list(GET ENTRY 1 PARAMETERS)
    string(APPEND D3DX_STUBS "extern \"C\" int __stdcall ${NAME}(${PARAMETERS}) { return 0; }\n")
    string(APPEND D3DX_NAMES "${NAME}\n")
endforeach()
file(WRITE "${D3DX}.cpp" "${D3DX_STUBS}")
file(WRITE "${D3DX}.def" "LIBRARY d3dx9_43\nEXPORTS\n${D3DX_NAMES}")
execute_process(COMMAND "${CMAKE_CXX_COMPILER}" /nologo /c /Zl "/Fo${D3DX}.obj" "${D3DX}.cpp"
                OUTPUT_QUIET COMMAND_ERROR_IS_FATAL ANY)
execute_process(COMMAND "${CMAKE_AR}" /nologo /machine:x86 "/def:${D3DX}.def" "/out:${D3DX}.lib" "${D3DX}.obj"
                OUTPUT_QUIET COMMAND_ERROR_IS_FATAL ANY)
target_link_libraries(game PRIVATE "${D3DX}.lib")

# The game's start-up code calls plain functions of steam_api.dll. This import library serves them without the SDK.
set(STEAM_API "${CMAKE_BINARY_DIR}/imports/steam_api")
set(STEAM_API_STUBS "")
set(STEAM_API_NAMES "")
foreach(NAME IN ITEMS SteamAPI_RestartAppIfNecessary SteamAPI_RunCallbacks SteamAPI_Shutdown)
    string(APPEND STEAM_API_STUBS "extern \"C\" int __cdecl ${NAME}() { return 0; }\n")
    string(APPEND STEAM_API_NAMES "${NAME}\n")
endforeach()
file(WRITE "${STEAM_API}.cpp" "${STEAM_API_STUBS}")
file(WRITE "${STEAM_API}.def" "LIBRARY steam_api\nEXPORTS\n${STEAM_API_NAMES}")
execute_process(COMMAND "${CMAKE_CXX_COMPILER}" /nologo /c /Zl "/Fo${STEAM_API}.obj" "${STEAM_API}.cpp"
                OUTPUT_QUIET COMMAND_ERROR_IS_FATAL ANY)
execute_process(COMMAND "${CMAKE_AR}" /nologo /machine:x86 "/def:${STEAM_API}.def" "/out:${STEAM_API}.lib" "${STEAM_API}.obj"
                OUTPUT_QUIET COMMAND_ERROR_IS_FATAL ANY)
target_link_libraries(game PRIVATE "${STEAM_API}.lib" gdiplus.lib)

# Steamworks SDK v1.26a, the one with the game's steam_api.dll. Its license
# allows local use only, so it is never committed: extract it to
# .toolchain/steamworks-126a. Without it, src/steam/ is left out of the build.
set(STEAMWORKS "${CMAKE_SOURCE_DIR}/.toolchain/steamworks-126a")
file(GLOB_RECURSE STEAM_SOURCES CONFIGURE_DEPENDS src/steam/*.c src/steam/*.cpp)
# Configure again when the SDK comes or goes. Its files keep the zip's old
# times, so the folder that holds it is the input that changes.
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
    "${CMAKE_SOURCE_DIR}/.toolchain" "${STEAMWORKS}/public/steam/steam_api.h")
if(EXISTS "${STEAMWORKS}/public/steam/steam_api.h")
    target_include_directories(game PRIVATE "${STEAMWORKS}/public")
    target_link_libraries(game PRIVATE "${STEAMWORKS}/redistributable_bin/steam_api.lib")
else()
    message(STATUS "No Steamworks SDK in ${STEAMWORKS}: src/steam/ is not built")
    set_source_files_properties(${STEAM_SOURCES} PROPERTIES HEADER_FILE_ONLY TRUE)
endif()
