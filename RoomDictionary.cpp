#include "RoomDictionary.h"

using namespace std;

RoomDictionary::RoomDictionary(size_t bucketCount)
    : buckets_(bucketCount)
{
}

size_t RoomDictionary::indexFor(unsigned key) const
{
    return key % bucketCount();
}

bool RoomDictionary::put(unsigned key, const string &value)
{
    auto &bucket = buckets_[indexFor(key)];

    // Update the value if this key already exists.
    for (auto &entry : bucket)
    {
        if (entry.first == key)
        {
            entry.second = value;
            return false;
        }
    }

    // Otherwise, add a new key-value pair.
    bucket.push_back({key, value});
    entryCount_++;

    return true;
}

optional<string> RoomDictionary::find(unsigned key) const
{
    const auto &bucket = buckets_[indexFor(key)];

    for (const auto &entry : bucket)
    {
        if (entry.first == key)
        {
            return entry.second;
        }
    }

    return nullopt;
}

bool RoomDictionary::erase(unsigned key)
{
    auto &bucket = buckets_[indexFor(key)];

    for (auto position = bucket.begin();
         position != bucket.end();
         ++position)
    {
        if (position->first == key)
        {
            bucket.erase(position);
            entryCount_--;

            return true;
        }
    }

    return false;
}

size_t RoomDictionary::size() const
{
    return entryCount_;
}

size_t RoomDictionary::bucketCount() const
{
    return buckets_.size();
}
