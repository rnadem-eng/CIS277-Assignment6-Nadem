# CIS-277 Assignment 6: Campus Room Directory

## Student

Robeul Nadem

## Design

### Initial plan

I will use a fixed number of buckets. Each bucket will contain a vector of room ID and location-name pairs.

I will choose a bucket using `key % bucketCount()`. Different keys can share a bucket. I will search that bucket for the exact key before inserting.

If the key already exists, I will replace its value without changing the entry count. Otherwise, I will add a new pair and increase the count.

When deleting, I will remove only the matching pair and decrease the count. Other entries in the bucket will remain.

### Predictions before implementation

These predictions were prepared with AI assistance.

With seven buckets:

```text
10 % 7 = 3
17 % 7 = 3
11 % 7 = 4
24 % 7 = 3
```

After the four insertions:

```text
Bucket 0: empty
Bucket 1: empty
Bucket 2: empty
Bucket 3: (10, Library), (17, Tutoring), (24, Computer Lab)
Bucket 4: (11, Cafeteria)
Bucket 5: empty
Bucket 6: empty

Size: 4
```

Updating key 17 changes Tutoring to Math Center. The size stays 4, and put returns false.

Deleting key 17 leaves:

```text
Bucket 0: empty
Bucket 1: empty
Bucket 2: empty
Bucket 3: (10, Library), (24, Computer Lab)
Bucket 4: (11, Cafeteria)
Bucket 5: empty
Bucket 6: empty

Size: 3
```

### Additional test prediction

With one bucket, keys 4, 9, and 15 will all share it. Updating key 9 to East will keep the size at 3. Deleting keys 4 and 15 will leave key 9 with value East and size 1. The bucket count will remain 1.

### Implementation

I used the instructor's supplied RoomDictionary.h declarations and private storage. The implementation uses separate chaining with a vector of buckets.

The private helper `indexFor()` calculates the bucket index using the key modulo the bucket count. Each operation searches only that bucket.

`find()` returns a copied string inside an optional. An empty stored string is a valid value; nullopt means the key is missing.

The bucket count stays fixed. An entry counter allows size() to return without searching the table.

## How to Compile

Run these commands from the project folder using a C++23 compiler.

Compile the demonstration:

```bash
clang++ -std=c++23 -Wall -Wextra -pedantic main.cpp RoomDictionary.cpp -o room_directory
```

Compile the student tests:

```bash
clang++ -std=c++23 -Wall -Wextra -pedantic -I. tests/student_tests.cpp RoomDictionary.cpp -o student_tests
```

With GCC, replace clang++ with a C++23-capable g++ command.

## How to Run

Run the demonstration:

```bash
./room_directory
```

Run the student tests:

```bash
./student_tests
```

Run the instructor's validator:

```bash
python3 validate.py
```

## Tests and Results

### Classroom sequence

1. Insert 10 with Library, 17 with Tutoring, 11 with Cafeteria, and 24 with Computer Lab.
   Expected: each put returns true, all values can be found, and size becomes 4.
   Actual: matched. PASS.

2. Find key 31.
   Expected: no value, even though its bucket contains other keys. Size stays 4.
   Actual: matched. PASS.

3. Update key 17 to Math Center.
   Expected: put returns false, find returns Math Center, and size stays 4.
   Actual: matched. PASS.

4. Delete key 17.
   Expected: erase returns true, find returns no value, and size becomes 3.
   Actual: matched. PASS.

5. Find keys 10, 24, and 11 after deletion.
   Expected: Library, Computer Lab, and Cafeteria remain stored.
   Actual: matched. PASS.

6. Delete key 17 again.
   Expected: false, with size still 3.
   Actual: matched. PASS.

7. Reinsert key 17 with Advising.
   Expected: true, find returns Advising, and size becomes 4.
   Actual: matched. PASS.

### Additional student tests

1. Empty directory:
   Expected size 0, default bucket count 7, missing lookup returns no value, and missing deletion returns false.
   Actual: matched. PASS.

2. Three buckets with keys 2, 5, and 8:
   Expected all keys to share bucket 2. Deleting key 5 should leave keys 2 and 8, with size 2 and bucket count 3.
   Actual: matched. PASS.

3. Key zero and empty values:
   Expected key 0 to work normally. An empty stored string should have a value in its optional, while a missing key should return nullopt. Updating to an empty string should not change size.
   Actual: matched. PASS.

4. One-bucket directory:
   Inserted keys 4, 9, and 15, updated 9 to East, and deleted 4 and 15.
   Expected only key 9 to remain, with size 1 and bucket count 1.
   Actual: matched. PASS.

5. Reuse after removing all entries:
   Expected deleting the last entry to produce size 0, then reinserting key 4 to succeed with size 1.
   Actual: matched. PASS.

6. Independent objects and copied values:
   Expected two dictionaries to store different values for the same key independently. Changing the original input string or a returned copy should not change stored data.
   Actual: matched. PASS.

### Test summary

All six groups of student tests passed.

The instructor's validator reported:

```text
94/94 public checks passed
```

The validator exited with code 0.

The demonstration initially had a linker error. After checking the implementation, saving the files, and rebuilding, the program ran. The exact original cause was not confirmed.

## Analysis Questions

### 1. Which keys collide, and how is that different from a repeated key?

With seven buckets:

```text
10 % 7 = 3
17 % 7 = 3
11 % 7 = 4
24 % 7 = 3
```

Keys 10, 17, and 24 collide because they are different keys with the same bucket index. Separate chaining stores all three in bucket 3.

Inserting key 17 again is different. It is the same key, so its value is updated instead of adding another entry. The size does not increase.

### 2. How does deleting 17 preserve 10 and 24?

In RoomDictionary.cpp, erase() searches the selected bucket and compares each pair's key with the requested key.

When it finds a match, it calls:

```cpp
bucket.erase(position);
entryCount_--;
return true;
```

Only that pair is removed. The vector may shift later entries, but their keys and values remain stored. The immediate return also avoids using the iterator after erase invalidates it.

### 3. How would linear probing handle these keys?

This is a separate written example, not the implemented dictionary.

With seven slots:

- Key 10 hashes to 3 and occupies slot 3.
- Key 17 hashes to 3, finds it occupied, and occupies slot 4.
- Key 11 hashes to 4, finds it occupied, and occupies slot 5.
- Key 24 hashes to 3 and checks slots 3, 4, and 5 before occupying slot 6.

After insertion:

```text
Slot 0: empty
Slot 1: empty
Slot 2: empty
Slot 3: 10
Slot 4: 17
Slot 5: 11
Slot 6: 24
```

After deleting 17 with a tombstone:

```text
Slot 0: empty
Slot 1: empty
Slot 2: empty
Slot 3: 10
Slot 4: tombstone
Slot 5: 11
Slot 6: 24
```

Looking up 24 checks:

```text
3 → 4 → 5 → 6
```

Lookup continues through slot 4 because a tombstone means an entry used to be there. Other entries may have been placed farther along the probe sequence. Treating it as a never-used empty slot could incorrectly report that 24 is missing.

### 4. What are the load factor and performance costs?

After four insertions:

```text
alpha = entries / buckets
alpha = 4 / 7
alpha ≈ 0.57
```

With well-distributed keys, bucket searches take expected O(1 + alpha) time. With a controlled load factor, put, find, and erase have expected O(1) structural cost. Vector insertion is amortized; an individual insertion may require reallocation.

If all n entries collide, put, find, and erase can take O(n) time. Erasing from a bucket vector may also shift its later entries.

This table does not resize. As more entries are added, alpha increases and average bucket searches become longer.

Both size() and bucketCount() take O(1) time.

The table uses O(n + m) structural space for n entries and m buckets, plus the characters stored in the strings. Copying a value of length L adds O(L) work to insertion, updating, or successful lookup. These string costs are separate from the bucket-search bounds.

## AI Use

I used ChatGPT to help with the bucket predictions, implementation, demonstration, tests, and README explanations. I used the instructor's supplied header and kept the public checks unchanged.

I kept the suggested implementation without major algorithm changes. One design choice was to search for the exact key before inserting, so a repeated key updates its value rather than increasing the count.

The classroom test checked this by updating key 17 and confirming that size stayed 4. The three-bucket test checked that deleting a colliding entry preserved its neighbors.

I verified the work by compiling in C++23 mode, running the student tests, and running the public validator. All student tests and 94 public checks passed.

I learned that a collision involves different keys sharing a bucket, while a repeated key updates an existing entry. I still need practice explaining the difference between separate chaining and linear probing with tombstones.