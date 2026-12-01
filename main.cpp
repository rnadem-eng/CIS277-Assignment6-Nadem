#include "RoomDictionary.h"

#include <iostream>

using namespace std;

void showRoom(const RoomDictionary &directory, unsigned key)
{
    optional<string> result = directory.find(key);

    cout << "Find " << key << ": ";

    if (result.has_value())
    {
        cout << '"' << result.value() << '"';
    }
    else
    {
        cout << "No value";
    }

    cout << '\n';
}

void showSize(const RoomDictionary &directory)
{
    cout << "Size: " << directory.size() << "\n\n";
}

int main()
{
    RoomDictionary directory;

    cout << boolalpha;
    cout << "Campus Room Directory\n";
    cout << "Buckets: " << directory.bucketCount() << '\n';
    cout << "Initial size: " << directory.size() << "\n\n";

    cout << "Insert 10: "
         << directory.put(10, "Library") << '\n';

    cout << "Insert 17: "
         << directory.put(17, "Tutoring") << '\n';

    cout << "Insert 11: "
         << directory.put(11, "Cafeteria") << '\n';

    cout << "Insert 24: "
         << directory.put(24, "Computer Lab") << '\n';

    showSize(directory);

    cout << "Home buckets:\n";

    for (unsigned key : {10u, 17u, 11u, 24u})
    {
        cout << key << " -> bucket "
             << key % directory.bucketCount() << '\n';
    }

    cout << '\n';

    showRoom(directory, 17);
    showSize(directory);

    cout << "Key 31 has home bucket "
         << 31 % directory.bucketCount() << '\n';
    showRoom(directory, 31);
    showSize(directory);

    cout << "Update 17 to Math Center: "
         << directory.put(17, "Math Center") << '\n';
    showRoom(directory, 17);
    showSize(directory);

    cout << "Erase 17: " << directory.erase(17) << '\n';
    showRoom(directory, 17);
    showSize(directory);

    cout << "Other colliding entries remain:\n";
    showRoom(directory, 10);
    showRoom(directory, 24);
    showSize(directory);

    cout << "Erase 17 again: "
         << directory.erase(17) << '\n';
    showSize(directory);

    cout << "Insert 17 with Advising: "
         << directory.put(17, "Advising") << '\n';
    showRoom(directory, 17);
    showSize(directory);

    return 0;
}