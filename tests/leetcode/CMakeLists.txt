# Build one test executable per LeetCode topic source.  Each test source
# includes the corresponding oj/leetcode implementation and defines its own
# TEST_CASE(...) functions.  One CTest entry is registered per TEST_CASE.

file(GLOB test_sources CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/*_test.cpp")

# Collect tests first, then register them sorted by LeetCode problem number.
# This makes the default `ctest` order follow ascending problem numbers
# (for example 2, 3, 9, 11, ...) instead of topic/source file order.
set(leetcode_test_entries "")

foreach(test_source IN LISTS test_sources)
    get_filename_component(topic "${test_source}" NAME_WE)
    string(REGEX REPLACE "_test$" "" topic "${topic}")
    set(test_target "leetcode_test_${topic}")

    add_executable("${test_target}" "${test_source}")
    # Re-run CMake when a test source changes, so newly added TEST_CASEs are
    # picked up by CTest on the next build without a manual reconfigure.
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${test_source}")

    # Discover test cases declared as TEST_CASE(identifier) at the start of a
    # line and register each one as a CTest test.
    file(STRINGS "${test_source}" case_lines
         REGEX "^[ \t]*TEST_CASE\\([A-Za-z_][A-Za-z0-9_]*\\)")

    if(case_lines)
        foreach(case_line IN LISTS case_lines)
            string(REGEX REPLACE
                   "^[ \t]*TEST_CASE\\(([A-Za-z_][A-Za-z0-9_]*)\\).*$"
                   "\\1" case_name "${case_line}")
            # TEST_CASE identifiers already start with "leetcode"; strip that
            # redundant prefix from the CTest name.  The original identifier is
            # still passed to the executable so doctest can find the case.
            string(REGEX REPLACE "^leetcode" "" display_case_name "${case_name}")
            if(display_case_name STREQUAL "")
                set(display_case_name "${case_name}")
            endif()
            set(test_name "leetcode.${topic}.${display_case_name}")

            # Test case identifiers start with their LeetCode problem number.
            if(case_name MATCHES "^[A-Za-z_]+_([0-9]+)")
                set(problem_number "${CMAKE_MATCH_1}")
                string(LENGTH "${problem_number}" number_digits)
                math(EXPR padding "8 - ${number_digits}")
                if(padding GREATER 0)
                    string(REPEAT "0" ${padding} zeros)
                else()
                    set(zeros "")
                endif()
                set(problem_key "${zeros}${problem_number}")
            else()
                set(problem_key "99999999")
            endif()

            list(APPEND leetcode_test_entries
                 "${problem_key}|${test_name}|${test_target}|${case_name}")
        endforeach()
    else()
        set(test_name "leetcode.${topic}")
        list(APPEND leetcode_test_entries
             "99999999|${test_name}|${test_target}|__all__")
    endif()
endforeach()

list(SORT leetcode_test_entries)

foreach(test_entry IN LISTS leetcode_test_entries)
    string(REPLACE "|" ";" test_fields "${test_entry}")
    list(GET test_fields 1 test_name)
    list(GET test_fields 2 test_target)
    list(GET test_fields 3 case_name)

    if(case_name STREQUAL "__all__")
        add_test(NAME "${test_name}" COMMAND "${test_target}")
    else()
        add_test(NAME "${test_name}" COMMAND "${test_target}" "${case_name}")
    endif()
    set_tests_properties("${test_name}" PROPERTIES LABELS "leetcode")
endforeach()

unset(leetcode_test_entries)
unset(test_sources)
