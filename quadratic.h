#ifndef QUADRATIC_H
#define QUADRATIC_H

#include <cstdint>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

template <class Key, class Value>
class Quadratic
{
public:
    using HashFunction = unsigned int (*)(Key);

    Quadratic(unsigned int capacity, const Key &emptyKey, HashFunction hash)
        : emptyKey_(emptyKey), hash_(hash), table_(capacity, {emptyKey, Value{}})
    {
        if (capacity == 0 || hash == nullptr)
        {
            throw std::invalid_argument("Quadratic requires a positive capacity and a hash function");
        }
    }

    void put(const Key &key, const Value &value)
    {
        if (key == emptyKey_)
        {
            throw std::invalid_argument("The empty marker is reserved");
        }

        const auto index = findSlot(key);
        if (index == table_.size())
        {
            throw std::overflow_error("Quadratic probing found no free slot");
        }

        table_[index].second = value;
        table_[index].first = key;
    }

    Value get(const Key &key) const
    {
        const auto index = findSlot(key);
        if (key == emptyKey_ || index == table_.size() || table_[index].first == emptyKey_)
        {
            throw std::out_of_range("Key not found");
        }
        return table_[index].second;
    }

    std::string toString() const
    {
        std::ostringstream output;
        for (unsigned int index = 0; index < table_.size(); ++index)
        {
            const auto &entry = table_[index];
            if (!(entry.first == emptyKey_))
            {
                output << '(' << index << ' ' << entry.first << " : " << entry.second << ") ";
            }
        }
        return output.str();
    }

private:
    unsigned int findSlot(const Key &key) const
    {
        const auto capacity = static_cast<unsigned int>(table_.size());
        const auto start = hash_(key) % capacity;

        for (std::uint64_t step = 0; step < capacity; ++step)
        {
            const auto index = static_cast<unsigned int>((start + step * step) % capacity);
            const auto &storedKey = table_[index].first;
            if (storedKey == emptyKey_ || storedKey == key)
            {
                return index;
            }
        }

        return capacity;
    }

    Key emptyKey_;
    HashFunction hash_;
    std::vector<std::pair<Key, Value>> table_;
};

#endif
