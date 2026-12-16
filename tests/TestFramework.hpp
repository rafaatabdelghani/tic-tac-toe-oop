#pragma once
// Minimal, dependency-free unit test framework.
//   TEST_CASE(name) { CHECK(x); CHECK_EQ(a, b); CHECK_THROWS_AS(expr, Type); REQUIRE(x); }

#include <exception>
#include <functional>
#include <iostream>
#include <string>
#include <vector>

namespace testfw {

struct TestCase {
    std::string name;
    std::function<void()> fn;
};

inline std::vector<TestCase>& registry() {
    static std::vector<TestCase> tests;
    return tests;
}

inline int& currentFailures() {
    static int failures = 0;
    return failures;
}

struct Registrar {
    Registrar(const char* name, std::function<void()> fn) {
        registry().push_back({name, std::move(fn)});
    }
};

/// Thrown by REQUIRE to abort the current test case.
struct RequireFailed {};

inline void reportFailure(const char* file, int line, const std::string& what) {
    ++currentFailures();
    std::cerr << "    FAILED " << file << ':' << line << ": " << what << '\n';
}

inline int runAll() {
    int passed = 0;
    int failed = 0;
    for (const auto& test : registry()) {
        currentFailures() = 0;
        try {
            test.fn();
        } catch (const RequireFailed&) {
            // already reported
        } catch (const std::exception& e) {
            reportFailure(__FILE__, __LINE__, std::string("unexpected exception: ") + e.what());
        } catch (...) {
            reportFailure(__FILE__, __LINE__, "unexpected non-std exception");
        }
        if (currentFailures() == 0) {
            ++passed;
            std::cout << "  [PASS] " << test.name << '\n';
        } else {
            ++failed;
            std::cout << "  [FAIL] " << test.name << '\n';
        }
    }
    std::cout << "\n" << passed << " passed, " << failed << " failed, "
              << registry().size() << " total\n";
    return failed == 0 ? 0 : 1;
}

}  // namespace testfw

#define TTT_CONCAT_INNER(a, b) a##b
#define TTT_CONCAT(a, b) TTT_CONCAT_INNER(a, b)

#define TEST_CASE(name)                                                              \
    static void name();                                                              \
    static const ::testfw::Registrar TTT_CONCAT(registrar_, name){#name, &name};     \
    static void name()

#define CHECK(expr)                                                                  \
    do {                                                                             \
        if (!(expr)) ::testfw::reportFailure(__FILE__, __LINE__, "CHECK(" #expr ")"); \
    } while (false)

#define REQUIRE(expr)                                                                  \
    do {                                                                               \
        if (!(expr)) {                                                                 \
            ::testfw::reportFailure(__FILE__, __LINE__, "REQUIRE(" #expr ")");          \
            throw ::testfw::RequireFailed{};                                           \
        }                                                                              \
    } while (false)

#define CHECK_EQ(a, b)                                                                 \
    do {                                                                               \
        if (!((a) == (b))) ::testfw::reportFailure(__FILE__, __LINE__, "CHECK_EQ(" #a ", " #b ")"); \
    } while (false)

#define CHECK_THROWS_AS(expr, ExceptionType)                                           \
    do {                                                                               \
        bool caught_ = false;                                                          \
        try {                                                                          \
            (void)(expr);                                                              \
        } catch (const ExceptionType&) {                                               \
            caught_ = true;                                                            \
        } catch (...) {                                                                \
        }                                                                              \
        if (!caught_)                                                                  \
            ::testfw::reportFailure(__FILE__, __LINE__,                                \
                                    "CHECK_THROWS_AS(" #expr ", " #ExceptionType ")"); \
    } while (false)
