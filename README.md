# Call Stats

A command-line tool that reads call records from `calls.txt` and computes:
- The **top 3 distinct highest scores**
- The **average call score** across all calls
- The **most frequent non-zero error code** (`0` is treated as no error)

## Time & Space Complexity

- **Time complexity:** `O(n)` average, where `n` is the number of rows in `calls.txt`. The file is scanned once with `O(1)` average hash map updates, followed by an `O(k)` scan over the unique error codes (`k <= n`).
- **Space complexity:** `O(k)`, where `k` is the number of unique non-zero error codes stored in the frequency map (`O(n)` worst case). `TopThree` and `AverageScore` each use `O(1)` space.

## How to Run

```bash
g++ -std=c++17 main.c++ -o main
./main
```
