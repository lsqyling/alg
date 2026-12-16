
file(GLOB_RECURSE src_list LIST_DIRECTORIES false
        CONFIGURE_DEPENDS *.cpp
)

# Header-style solution files with no main() — cannot link as executables.
# They are kept in the repo for reference and are not built.
list(FILTER src_list EXCLUDE REGEX "/(linklist1|list)\\.cpp$")

foreach (v_ ${src_list})
    get_better_target_name(target_name ${v_})
    add_executable("${target_name}" ${v_})
endforeach ()

unset(src_list)


