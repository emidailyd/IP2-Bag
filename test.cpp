#include "Bag.h"
#include <fstream>
#include <iostream>
#include <string>

using namespace Ip2;

namespace {
int total = 0;
int passed = 0;
std::ofstream logFile;

void printBoth(const std::string& line) {
    std::cout << line << "\n";
    logFile << line << "\n";
}

void section(const char* name) {
    printBoth(std::string("--- ") + name + " ---");
}

void expectTrue(const char* name, bool condition) {
    ++total;
    if (condition) {
        ++passed;
        printBoth(std::string("[PASS] ") + name);
    } else {
        printBoth(std::string("[FAIL] ") + name);
    }
}

void expectEq(const char* name, int expected, int actual) {
    ++total;
    if (expected == actual) {
        ++passed;
        printBoth(std::string("[PASS] ") + name);
    } else {
        printBoth(std::string("[FAIL] ") + name + " expected=" + std::to_string(expected) + " actual=" + std::to_string(actual));
    }
}

template <typename ExceptionType, typename Fn>
void expectThrows(const char* name, Fn fn) {
    ++total;
    try {
        fn();
        printBoth(std::string("[FAIL] ") + name + " (no exception)");
    } catch (const ExceptionType&) {
        ++passed;
        printBoth(std::string("[PASS] ") + name);
    } catch (...) {
        printBoth(std::string("[FAIL] ") + name + " (wrong exception type)");
    }
}
}

int main() {
    logFile.open("log.txt", std::ios::trunc);
    if (!logFile.is_open()) {
        std::cout << "[FAIL] could not open log.txt\n";
        return 2;
    }

    try {
        printBoth("---------------------------------------");
        printBoth("BAG TEST SUITE");
        printBoth("---------------------------------------");
        printBoth("Diagnostic mode: stdout mirrored to log.txt");
        printBoth("No user input required");

        Bag bag;

    section("empty state");
    expectEq("size() returns 0", 0, bag.size());
    expectEq("uniqueCount() returns 0", 0, bag.uniqueCount());
    expectTrue("empty() returns true", bag.empty());
    expectTrue("operator!() returns true", !bag);

    section("add and read");
    bag.add(5);
    bag.add(5);
    bag.add(3);
    expectEq("count() counts duplicates", 2, bag.count(5));
    expectEq("operator[] returns count", 1, bag[3]);
    expectEq("size() reflects total elements", 3, bag.size());
    expectEq("uniqueCount() reflects distinct elements", 2, bag.uniqueCount());

    section("remove and update");
    bag.remove(5);
    expectEq("remove() decrements count", 1, bag.count(5));
    expectThrows<std::invalid_argument>("remove() rejects invalid count", [&]() { bag.remove(5, 0); });

    bag.update(3, 7);
    expectEq("update() transfers elements", 1, bag.count(7));
    expectEq("update() removes old value", 0, bag.count(3));
    expectThrows<std::invalid_argument>("update() throws for missing value", [&]() { bag.update(999, 1); });

    section("copy and assignment");
    Bag copy = bag;
    copy.add(42);
    expectEq("copy constructor does deep copy", 0, bag.count(42));

    Bag assigned;
    assigned = bag;
    assigned += 100;
    expectEq("operator= does deep copy", 0, bag.count(100));

    section("comparisons");
    Bag cmp1;
    Bag cmp2;
    cmp1.add(1);
    cmp1.add(3);
    cmp1.add(2);
    cmp2.add(1);
    cmp2.add(2);
    cmp2.add(3);
    expectTrue("operator== ignores insertion order", cmp1 == cmp2);

    cmp2.add(2);
    expectTrue("operator< compares by total size", cmp1 < cmp2);
    expectTrue("operator!= detects content difference", cmp1 != cmp2);

    section("stats and exceptions");
    Bag stats;
    stats += 8;
    stats += 1;
    stats += 8;
    expectEq("min() returns smallest element", 1, stats.min());
    expectEq("max() returns largest element", 8, stats.max());
    stats *= std::pair<int, int>{8, 9};
    expectEq("operator*= updates to new value", 2, stats.count(9));
    expectEq("operator*= removes old value", 0, stats.count(8));
    expectThrows<std::invalid_argument>("operator*= throws on missing value", [&]() { stats *= std::pair<int, int>{77, 88}; });

    stats.clear();
    expectTrue("clear() empties all elements", stats.empty());
    expectThrows<std::runtime_error>("min() throws on empty bag", [&]() { (void)stats.min(); });
    expectThrows<std::runtime_error>("max() throws on empty bag", [&]() { (void)stats.max(); });

        printBoth("---------------------------------------");
        printBoth(std::string("Passed ") + std::to_string(passed) + " / " + std::to_string(total) + " tests");
        printBoth(std::string("Failed ") + std::to_string(total - passed) + " / " + std::to_string(total) + " tests");
        printBoth("---------------------------------------");
        logFile.close();
        return (passed == total) ? 0 : 1;
    } catch (const std::exception& e) {
        printBoth(std::string("[FAIL] unexpected exception: ") + e.what());
    } catch (...) {
        printBoth("[FAIL] unexpected unknown exception");
    }

    logFile.close();
    return 2;
}