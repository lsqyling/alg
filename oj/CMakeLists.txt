
function(add_oj_module module_dir)
    file(GLOB_RECURSE module_sources LIST_DIRECTORIES false
            CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/${module_dir}/*.cpp"
    )

    # Header-style solution files with no main() — cannot link as executables.
    # They are kept in the repo for reference and are not built.
    list(FILTER module_sources EXCLUDE REGEX "/(linklist1|list)\\.cpp$")

    foreach (v_ IN LISTS module_sources)
        get_better_target_name(target_name ${v_})
        add_executable("${target_name}" ${v_})
    endforeach ()
endfunction()

if (BUILD_LEETCODE)
    add_oj_module(leetcode)
endif ()

if (BUILD_OJ_PAT)
    add_oj_module(pat)
endif ()

if (BUILD_OJ_NOWCODER)
    add_oj_module(nowcoder)
endif ()

if (BUILD_OJ_LADDER)
    add_oj_module(ladder)
endif ()

