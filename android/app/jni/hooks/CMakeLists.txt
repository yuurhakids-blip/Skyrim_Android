# Hook libraries for skyrim_gfx-1.9.2b compatibility
# Reverse-engineered from reference APK lib/*.so
#
# Architecture (from reference APK):
#   libhook_impl.so     - central hook implementation (exports hook_fopen, etc.)
#   libadrenotools.so   - Adreno GPU tools (KGSL memory, libvulkan, turbo)
#   libfile_redirect_hook.so - trampoline: fopen -> hook_impl::hook_fopen
#   libgsl_alloc_hook.so     - trampoline: gsl hooks -> hook_impl
#   libmain_hook.so     - trampoline: dlopen hooks -> hook_impl

# Central hook implementation
add_library(hook_impl SHARED
    hook_impl/hook_impl.c
)
target_include_directories(hook_impl PRIVATE
    ${PORT}/runtime
)
target_compile_definitions(hook_impl PRIVATE __ANDROID__)
target_compile_options(hook_impl PRIVATE -O2 -fPIC -Wno-everything)
target_link_libraries(hook_impl PRIVATE log android dl adrenotools)

# Adreno GPU tools library
add_library(adrenotools SHARED
    adrenotools/adrenotools.c
)
target_include_directories(adrenotools PRIVATE
    ${PORT}/runtime
)
target_compile_definitions(adrenotools PRIVATE __ANDROID__)
target_compile_options(adrenotools PRIVATE -O2 -fPIC -Wno-everything)
target_link_libraries(adrenotools PRIVATE log android dl)

# Trampoline libraries
add_library(file_redirect_hook SHARED
    file_redirect_hook/file_redirect_hook.c
)
target_compile_options(file_redirect_hook PRIVATE -O2 -fPIC -Wno-everything)
target_link_libraries(file_redirect_hook PRIVATE log android dl)

add_library(gsl_alloc_hook SHARED
    gsl_alloc_hook/gsl_alloc_hook.c
)
target_compile_options(gsl_alloc_hook PRIVATE -O2 -fPIC -Wno-everything)
target_link_libraries(gsl_alloc_hook PRIVATE log android dl)

add_library(main_hook SHARED
    main_hook/main_hook.c
)
target_compile_options(main_hook PRIVATE -O2 -fPIC -Wno-everything)
target_link_libraries(main_hook PRIVATE log android dl)
