#include "Bag.h"
#include <exception>
#include <iostream>

int main() {
    try {
        std::cout << "-- Bag (Multiset) demonstration --" << std::endl << std::endl;

        std::cout << "1) Creating empty Bag..." << std::endl;
        Ip2::Bag bag1;
        std::cout << "   " << bag1.toString() << std::endl << std::endl;

        std::cout << "2) Adding elements: 5, 3, 7, 3, 5, 5..." << std::endl;
        bag1.add(5);
        bag1.add(3);
        bag1.add(7);
        bag1.add(3);
        bag1.add(5);
        bag1.add(5);
        std::cout << "   " << bag1.toString() << std::endl << std::endl;

        std::cout << "3) Counting occurrences..." << std::endl;
        std::cout << "   count(5) = " << bag1.count(5) << std::endl;
        std::cout << "   count(3) = " << bag1.count(3) << std::endl;
        std::cout << "   count(9) = " << bag1.count(9) << std::endl << std::endl;

        std::cout << "4) Updating all 3's to 9's..." << std::endl;
        bag1.update(3, 9);
        std::cout << "   " << bag1.toString() << std::endl << std::endl;

        std::cout << "5) Removing one occurrence of 5..." << std::endl;
        bag1.remove(5, 1);
        std::cout << "   " << bag1.toString() << std::endl << std::endl;

        std::cout << "6) Using operator+= to add 1..." << std::endl;
        bag1 += 1;
        std::cout << "   " << bag1.toString() << std::endl << std::endl;

        std::cout << "7) Using operator-= to remove one 5..." << std::endl;
        bag1 -= 5;
        std::cout << "   " << bag1.toString() << std::endl << std::endl;

        std::cout << "8) Using operator*= to update 7 to 9..." << std::endl;
        bag1 *= std::pair<int, int>{7, 9};
        std::cout << "   " << bag1.toString() << std::endl << std::endl;

        std::cout << "9) Using operator[] to search..." << std::endl;
        std::cout << "   bag1[9] = " << bag1[9] << std::endl;
        std::cout << "   bag1[1] = " << bag1[1] << std::endl << std::endl;

        std::cout << "10) Testing copy constructor..." << std::endl;
        Ip2::Bag bag2 = bag1;
        std::cout << "    Original: " << bag1.toString() << std::endl;
        std::cout << "    Copy:     " << bag2.toString() << std::endl << std::endl;

        std::cout << "10.1) Testing assignment operator..." << std::endl;
        Ip2::Bag bagAssign;
        bagAssign = bag1;
        std::cout << "    Assigned: " << bagAssign.toString() << std::endl << std::endl;

        std::cout << "11) Testing comparison operators..." << std::endl;
        std::cout << "    bag1 == bag2: " << (bag1 == bag2) << std::endl;
        std::cout << "    bag1 != bag2: " << (bag1 != bag2) << std::endl;

        bag2 += 10;
        std::cout << "    After adding 10 to bag2:" << std::endl;
        std::cout << "    bag1 < bag2:  " << (bag1 < bag2) << std::endl;
        std::cout << "    bag1 <= bag2: " << (bag1 <= bag2) << std::endl;
        std::cout << "    bag1 > bag2:  " << (bag1 > bag2) << std::endl;
        std::cout << "    bag1 >= bag2: " << (bag1 >= bag2) << std::endl << std::endl;

        std::cout << "12) Testing operator! (empty check)..." << std::endl;
        std::cout << "    !bag1 (should be false): " << (!bag1) << std::endl;
        Ip2::Bag emptyBag;
        std::cout << "    !emptyBag (should be true): " << (!emptyBag) << std::endl << std::endl;

        std::cout << "13) Testing utility methods..." << std::endl;
        std::cout << "    size(): " << bag1.size() << std::endl;
        std::cout << "    uniqueCount(): " << bag1.uniqueCount() << std::endl;
        std::cout << "    empty(): " << bag1.empty() << std::endl;
        std::cout << "    min(): " << bag1.min() << std::endl;
        std::cout << "    max(): " << bag1.max() << std::endl << std::endl;

        std::cout << "14) Clearing bag1..." << std::endl;
        bag1.clear();
        std::cout << "    " << bag1.toString() << std::endl << std::endl;

        std::cout << "15) Testing exception handling..." << std::endl;
        try {
            bag1.min();
        } catch (const std::exception& e) {
            std::cout << "    Caught expected exception: " << e.what() << std::endl;
        }

        try {
            bag1.update(99, 100);
        } catch (const std::exception& e) {
            std::cout << "    Caught expected exception: " << e.what() << std::endl;
        }

        try {
            Ip2::Bag bag3;
            bag3 += 5;
            bag3 *= std::pair<int, int>{5, 100};
            bag3 *= std::pair<int, int>{99, 100};
        } catch (const Ip2::BagException& e) {
            std::cout << "    Caught custom BagException: " << e.what() << std::endl;
        } catch (const std::invalid_argument& e) {
            std::cout << "    Caught exception for missing value: " << e.what() << std::endl;
        }
    
        std::cout << std::endl << "-- Demonstration complete --" << std::endl;
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Unexpected error: " << e.what() << std::endl;
    } catch (...) {
        std::cerr << "Unexpected unknown error" << std::endl;
    }

    return 1;
}