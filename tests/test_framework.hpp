#pragma once

#include <algorithm>
#include <cmath>
#include <exception>
#include <iostream>
#include <sstream>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

// A very small header-only test framework.  It deliberately mirrors the
// TEST_CASE / CHECK_* vocabulary used by Catch2 and GoogleTest so that tests
// remain easy to read, while keeping this project dependency-free.
namespace testfw {
inline int &failure_count() {
    static int failures = 0;
    return failures;
}

inline void report_failure(const char *file, int line, const std::string &message) {
    ++failure_count();
    std::cerr << file << ':' << line << ": FAILED\n"
              << "    " << message << '\n';
}

template <typename T> std::string to_string(const T &value);

template <typename T> std::string range_to_string(const T &value) {
    std::string result = "[";
    bool first = true;
    for (const auto &item : value) {
        if (!first) result += ", ";
        first = false;
        result += to_string(item);
    }
    result += ']';
    return result;
}

template <typename T> std::string to_string(const T &value) {
    using Decayed = std::decay_t<T>;
    if constexpr (std::is_same_v<Decayed, std::string>) {
        return '"' + value + '"';
    } else if constexpr (std::is_same_v<Decayed, char>) {
        return std::string(1, value);
    } else if constexpr (std::is_same_v<Decayed, bool>) {
        return value ? "true" : "false";
    } else if constexpr (std::is_arithmetic_v<Decayed>) {
        return std::to_string(value);
    } else if constexpr (requires(std::ostream &os, const T &v) { os << v; }) {
        std::ostringstream os;
        os << value;
        return os.str();
    } else if constexpr (requires {
                             value.begin();
                             value.end();
                         }) {
        return range_to_string(value);
    } else {
        return "<unprintable>";
    }
}

template <typename A, typename B> std::string pair_to_string(const std::pair<A, B> &value) {
    return "(" + to_string(value.first) + ", " + to_string(value.second) + ")";
}

struct TestCase {
    std::string name;
    void (*function)();
};

inline std::vector<TestCase> &registry() {
    static std::vector<TestCase> tests;
    return tests;
}

struct Registrar {
    Registrar(const char *name, void (*function)()) {
        registry().push_back({name, function});
    }
};

template <typename Container> Container sorted(Container values) {
    std::sort(values.begin(), values.end());
    return values;
}

inline int run_all(int argc, char **argv) {
    std::string filter;
    if (argc > 1) filter = argv[1];

    int executed = 0;
    for (const auto &test : registry()) {
        if (!filter.empty() && test.name != filter) continue;

        ++executed;
        const int failures_before = failure_count();
        try {
            test.function();
        } catch (const std::exception &ex) {
            report_failure(test.name.c_str(), 0, std::string("uncaught exception: ") + ex.what());
        } catch (...) {
            report_failure(test.name.c_str(), 0, "uncaught non-standard exception");
        }

        if (failure_count() != failures_before) std::cerr << "  in test case: " << test.name << '\n';
    }

    if (executed == 0) {
        std::cerr << "No test case matched filter '" << filter << "'\n";
        return 2;
    }

    if (failure_count() == 0) {
        std::cout << "All " << executed << " test case(s) passed.\n";
        return 0;
    }

    std::cerr << failure_count() << " assertion(s) failed in " << executed << " test case(s).\n";
    return 1;
}
}

#define TESTFW_CONCAT_IMPL(a, b) a##b
#define TESTFW_CONCAT(a, b) TESTFW_CONCAT_IMPL(a, b)

#define TEST_CASE(name)                                                                                                \
    static void TESTFW_CONCAT(test_case_, name)();                                                                     \
    static ::testfw::Registrar TESTFW_CONCAT(test_registrar_, name)(#name, &TESTFW_CONCAT(test_case_, name));          \
    static void TESTFW_CONCAT(test_case_, name)()

#define CHECK_TRUE(expression)                                                                                         \
    do {                                                                                                               \
        if (!(expression)) ::testfw::report_failure(__FILE__, __LINE__, "CHECK_TRUE(" #expression ") failed");         \
    } while (false)

#define CHECK_FALSE(expression)                                                                                        \
    do {                                                                                                               \
        if ((expression)) ::testfw::report_failure(__FILE__, __LINE__, "CHECK_FALSE(" #expression ") failed");         \
    } while (false)

#define CHECK_EQ(actual_expression, expected_expression)                                                               \
    do {                                                                                                               \
        const auto &actual_value = (actual_expression);                                                                \
        const auto &expected_value = (expected_expression);                                                            \
        if (!(actual_value == expected_value))                                                                         \
            ::testfw::report_failure(                                                                                  \
                __FILE__, __LINE__,                                                                                    \
                std::string("CHECK_EQ(" #actual_expression ", " #expected_expression ") failed\n    actual: ") +       \
                    ::testfw::to_string(actual_value) + "\n    expected: " + ::testfw::to_string(expected_value));     \
    } while (false)

#define CHECK_NE(actual_expression, expected_expression)                                                               \
    do {                                                                                                               \
        const auto &actual_value = (actual_expression);                                                                \
        const auto &expected_value = (expected_expression);                                                            \
        if ((actual_value == expected_value))                                                                          \
            ::testfw::report_failure(                                                                                  \
                __FILE__, __LINE__,                                                                                    \
                std::string("CHECK_NE(" #actual_expression ", " #expected_expression ") failed: ") +                   \
                    ::testfw::to_string(actual_value));                                                                \
    } while (false)

#define CHECK_NEAR(actual_expression, expected_expression, tolerance)                                                  \
    do {                                                                                                               \
        const double actual_value = static_cast<double>(actual_expression);                                            \
        const double expected_value = static_cast<double>(expected_expression);                                        \
        if (!(std::abs(actual_value - expected_value) <= (tolerance)))                                                 \
            ::testfw::report_failure(                                                                                  \
                __FILE__, __LINE__,                                                                                    \
                std::string("CHECK_NEAR(" #actual_expression ", " #expected_expression ") failed\n    actual: ") +     \
                    ::testfw::to_string(actual_value) + "\n    expected: " + ::testfw::to_string(expected_value) +     \
                    "\n    tolerance: " + ::testfw::to_string(tolerance));                                             \
    } while (false)

int main(int argc, char **argv) {
    return testfw::run_all(argc, argv);
}
