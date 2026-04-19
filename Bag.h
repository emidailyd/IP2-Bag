#ifndef BAG_H
#define BAG_H

#include <string>
#include <stdexcept>

namespace Ip2 {
/**
 * @class Bag
 * @brief multiset (bag) implementation using binary search tree
 * @author Emilija Dailydžionytė
 * @note GitHub Copilot was used for debugging support and inline suggestions
 * @date March 2026
 */

class Bag {
    private:
        class Impl;
        Impl* pimpl;

    public:
        /**
         * @brief default constructor (creates empty bag)
         */
        Bag();

        /**
         * @brief copy constructor (performs deep copy)
         * @param other - Bag to copy from
         */
        Bag(const Bag& other);

        /**
         * @brief assignment operator (performs deep copy)
         * @param other - bag to assign from
         * @return Reference to Bag
         */
        Bag& operator=(const Bag& other);

        /**
         * @brief destructor (frees all allocated memory)
         */
        ~Bag();

        /**
         * @brief add element to bag (create/add)
         * @param value - element to add
         */
        void add(int value);

        /**
         * @brief get count of element occurences (read/view)
         * @param value - element to count
         * @return Number of occurences
         */
        int count(int value) const;

        /**
         * @brief update all occurrences of old value to new value (update/edit)
         * @param oldValue - value to replace
         * @param newValue - new value
         * @throws std::invalid_argument if oldValue not found
         */
        void update(int oldValue, int newValue);

        /**
         * @brief remove occurences of element (delete)
         * @param value - element to remove
         * @param occurences - how many to remove (default: 1)
         * @throws std::invalid_argument if value not found or occurences invalid
         */
        void remove(int value, int occurences = 1);

        /**
         * @brief remove all elements from bag
         */
        void clear();

        /**
         * @brief insert element (operator+= for create/add)
         * @param value - element to insert
         * @return Reference to bag
         */
        Bag& operator+=(int value);

        /**
         * @brief remove one occurence of element (operator -= for delete)
         * @param value - element to remove
         * @return Reference to Bag
         * @throws std::invalid_argument if value not found
         */
        Bag& operator-=(int value);

        /**
         * @brief update element using operator *= for edit
         * @param pair - std::pair containing (oldValue, newValue)
         * @return Reference to Bag
         * @throws std::invalid_argument if oldValue not found
         */
        Bag& operator*=(const std::pair<int, int>& pair);

        /**
         * @brief search by value, return count (operator[])
         * @param value - element to search for
         * @return Count of occurences
         */
        int operator[](int value) const;

        bool operator==(const Bag& other) const;
        bool operator!=(const Bag& other) const;
        bool operator<(const Bag& other) const;
        bool operator<=(const Bag& other) const;
        bool operator>(const Bag& other) const;
        bool operator>=(const Bag& other) const;

        /**
         * @brief check if bag is empty (operator!)
         * @return true if empty, otherwise false
         */
        bool operator!() const;

        /**
         * @brief get string representation of bag
         * @return String showing elements and their counts
         */
        std::string toString() const;

        /**
         * @brief get total number of elements (including duplicates)
         * @return Total size
         */
        int size() const;

        /**
         * @brief get number of unique elements
         * @return Number of distinct values
         */
        int uniqueCount() const;

        /**
         * @brief check if bag is empty
         * @return true if empty, otherwise false
         */
        bool empty() const;

        /**
         * @brief get minimum value in bag
         * @return Minimum value
         * @throws std::runtime_error if Bag is empty
         */
        int min() const;

        /**
         * @brief get maximum value in bag
         * @return Maximum value
         * @throws std::runtime_error if Bag is empty
         */
        int max() const;
};

/**
 * @class BagException
 * @brief custom exception for bag-specific errors
 */
class BagException : public std::runtime_error {
public:
    explicit BagException(const std::string& message)
        : std::runtime_error(message) {}
};

}

#endif