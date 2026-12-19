# vcpkg's own x64-windows-static, but for SDL's asserts: they keep the full path of SDL's sources, so
# the building computer's folders and user name, in the released DLL. SDL_FILE is SDL's own way to
# replace it; MSVC has no __FILE_NAME__, and the function's name is enough to find an assert.
set(VCPKG_TARGET_ARCHITECTURE x64)
set(VCPKG_CRT_LINKAGE static)
set(VCPKG_LIBRARY_LINKAGE static)
if(PORT STREQUAL "sdl3")
    set(VCPKG_C_FLAGS "/DSDL_FILE=__FUNCTION__")
    set(VCPKG_CXX_FLAGS "/DSDL_FILE=__FUNCTION__")
endif()
