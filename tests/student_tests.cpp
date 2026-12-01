#include "RoomDictionary.h"

#include <cassert>
#include <iostream>

using namespace std;

void testEmpty()
{
    RoomDictionary rooms;

    assert(rooms.size() == 0);
    assert(rooms.bucketCount() == 7);
    assert(!rooms.find(31).has_value());
    assert(!rooms.erase(31));
    assert(rooms.size() == 0);

    cout << "PASS: empty directory and missing keys\n";
}

void testClassroomSequence()
{
    RoomDictionary rooms;

    assert(rooms.put(10, "Library"));
    assert(rooms.put(17, "Tutoring"));
    assert(rooms.put(11, "Cafeteria"));
    assert(rooms.put(24, "Computer Lab"));
    assert(rooms.size() == 4);

    assert(rooms.find(10) == optional<string>{"Library"});
    assert(rooms.find(17) == optional<string>{"Tutoring"});
    assert(rooms.find(11) == optional<string>{"Cafeteria"});
    assert(rooms.find(24) == optional<string>{"Computer Lab"});

    // Key 31 shares a bucket but is not stored.
    assert(!rooms.find(31).has_value());
    assert(rooms.size() == 4);

    assert(!rooms.put(17, "Math Center"));
    assert(rooms.find(17) == optional<string>{"Math Center"});
    assert(rooms.size() == 4);

    assert(rooms.erase(17));
    assert(!rooms.find(17).has_value());
    assert(rooms.size() == 3);

    // Other entries must survive the deletion.
    assert(rooms.find(10) == optional<string>{"Library"});
    assert(rooms.find(24) == optional<string>{"Computer Lab"});
    assert(rooms.find(11) == optional<string>{"Cafeteria"});

    assert(!rooms.erase(17));
    assert(rooms.size() == 3);

    assert(rooms.put(17, "Advising"));
    assert(rooms.find(17) == optional<string>{"Advising"});
    assert(rooms.size() == 4);
    assert(rooms.bucketCount() == 7);

    cout << "PASS: classroom insert update erase and reinsert\n";
}

void testThreeBuckets()
{
    RoomDictionary rooms(3);

    assert(rooms.bucketCount() == 3);

    assert(rooms.put(2, "Room Two"));
    assert(rooms.put(5, "Room Five"));
    assert(rooms.put(8, "Room Eight"));
    assert(rooms.size() == 3);

    // All three keys belong to bucket 2.
    assert(rooms.erase(5));

    assert(!rooms.find(5).has_value());
    assert(rooms.find(2) == optional<string>{"Room Two"});
    assert(rooms.find(8) == optional<string>{"Room Eight"});
    assert(rooms.size() == 2);
    assert(rooms.bucketCount() == 3);

    cout << "PASS: three buckets and colliding deletion\n";
}

void testZeroAndEmptyValue()
{
    RoomDictionary rooms;

    assert(rooms.put(0, "Main Office"));
    assert(rooms.put(7, ""));
    assert(rooms.size() == 2);

    assert(rooms.find(0) == optional<string>{"Main Office"});

    optional<string> result = rooms.find(7);
    assert(result.has_value());
    assert(result.value().empty());

    assert(!rooms.find(14).has_value());

    // Updating to an empty value still preserves the key.
    assert(!rooms.put(0, ""));
    assert(rooms.find(0).has_value());
    assert(rooms.find(0).value().empty());
    assert(rooms.size() == 2);

    cout << "PASS: key zero and empty stored values\n";
}

void testChangedInput()
{
    // Extra case: every entry must share one bucket.
    RoomDictionary rooms(1);

    assert(rooms.put(4, "North"));
    assert(rooms.put(9, "South"));
    assert(rooms.put(15, "West"));
    assert(rooms.size() == 3);

    assert(!rooms.put(9, "East"));
    assert(rooms.size() == 3);

    // Delete the first entry, then the last entry.
    assert(rooms.erase(4));
    assert(rooms.erase(15));

    assert(rooms.find(9) == optional<string>{"East"});
    assert(rooms.size() == 1);
    assert(rooms.bucketCount() == 1);

    assert(rooms.erase(9));
    assert(rooms.size() == 0);

    assert(rooms.put(4, "Reopened"));
    assert(rooms.find(4) == optional<string>{"Reopened"});
    assert(rooms.size() == 1);

    cout << "PASS: one-bucket directory and reuse\n";
}

void testIndependentObjectsAndCopies()
{
    RoomDictionary first;
    RoomDictionary second;

    string name = "Library";
    assert(first.put(10, name));

    // Changing the input string must not change the stored value.
    name = "Changed";
    assert(first.find(10) == optional<string>{"Library"});

    assert(!second.find(10).has_value());
    assert(second.put(10, "Gym"));

    assert(first.find(10) == optional<string>{"Library"});
    assert(second.find(10) == optional<string>{"Gym"});

    // find returns an independent copy.
    optional<string> result = first.find(10);
    result.value() = "Changed copy";

    assert(first.find(10) == optional<string>{"Library"});
    assert(first.size() == 1);

    assert(first.erase(10));
    assert(second.find(10) == optional<string>{"Gym"});
    assert(second.size() == 1);

    cout << "PASS: independent objects and copied values\n";
}

int main()
{
    testEmpty();
    testClassroomSequence();
    testThreeBuckets();
    testZeroAndEmptyValue();
    testChangedInput();
    testIndependentObjectsAndCopies();

    cout << "All student tests passed.\n";
    return 0;
}