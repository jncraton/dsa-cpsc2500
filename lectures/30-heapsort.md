---
reading: '[Heapsort](https://opendsa-server.cs.vt.edu/OpenDSA/Books/CS3/html/Heapsort.html)'
teaching_goal: Students will understand the heap data structure and the heapsort algorithm.
learning_objectives:
  - Describe the heap data structure and its array representation
  - Explain the buildheap and removemax operations
  - Identify the time and space complexity of heapsort
  - Understand the advantages of heapsort for finding k-largest elements
  - Analyze the best-case performance for equal keys
---

# Heapsort

---

![Array-based Heap](https://upload.wikimedia.org/wikipedia/commons/c/c4/Binary_Heap_with_Array_Implementation.JPG)

## Heap Properties

- Complete binary tree: filled level by level
- Max-Heap: parent $\ge$ children
- Min-Heap: parent $\le$ children
- Array mapping:
  - Parent of $i$: $\lfloor (i-1)/2 \rfloor$
  - Left child of $i$: $2i + 1$
  - Right child of $i$: $2i + 2$

## Sift Down

- Moves one element down to satisfy the heap property

---

```cpp
void sift_down(std::vector<int> &A, int start, int end) {
  int root = start;
  while (root * 2 + 1 <= end) {
    int left = root * 2 + 1;
    int right = root * 2 + 2;

    int larger_child = left;
    if (right <= end && A[right] > A[left]) {
      larger_child = right;
    }
    
    if (A[root] < A[larger_child]) {
      std::swap(A[root], A[larger_child]);
      root = larger_child;
    } else {
      return;
    }
  }
}
```

## Buildheap

- Transforms an arbitrary array into a heap
- Works bottom-up from the last internal node
- Time complexity: $O(n)$
- Efficiently organizes data for extraction

---

```cpp
void build_heap(std::vector<int> &A) {
  int n = static_cast<int>(A.size());
  for (int i = n / 2 - 1; i >= 0; --i) {
    sift_down(A, i, n - 1);
  }
}
```

## Removemax

- Extracts the maximum element
- Swaps root with last element
- Reduces heap size
- Restores heap property (sift-down)
- Time complexity: $O(\log n)$

---

```cpp
  for (int i = n - 1; i > 0; --i) {
    std::swap(A[0], A[i]);
    sift_down(A, 0, i - 1);
  }
```

## Heapsort Algorithm

- Step 1: Build a MaxHeap from the array
- Step 2: Repeatedly remove the maximum
- Step 3: Place maximum at the end of the array
- Step 4: Repeat until array is sorted

## Implementation

```cpp
void heapsort(int A[], int n) {
  MaxHeap H(A, n, n);
  for (int i = 0; i < n; i++) {
    H.removemax();
  }
}
```

---

![Heap Sort](https://upload.wikimedia.org/wikipedia/commons/1/1b/Sorting_heapsort_anim.gif){height=428px}

---

<iframe width="560" height="315" src="https://www.youtube.com/embed/Xw2D9aJRBY4?si=JiEYUExJUJi5ELhx" title="YouTube video player" frameborder="0" allow="accelerometer; autoplay; clipboard-write; encrypted-media; gyroscope; picture-in-picture; web-share" referrerpolicy="strict-origin-when-cross-origin" allowfullscreen></iframe>

---

[Heapsort Practice](https://opendsa-server.cs.vt.edu/OpenDSA/Books/CS3/html/Heapsort.html#heapsort-proficiency-practice)

## Complexity Analysis

- Time: $O(n \log n)$ (Best, Average, Worst)
- Space: $O(1)$ (In-place)
- Comparison: Slower than Quicksort by constant factor
- Advantage: Guaranteed $O(n \log n)$ performance

## Special Case: k-Largest

- Find $k$ largest elements
- Build heap: $O(n)$
- Extract $k$ times: $O(k \log n)$
- Total: $O(n + k \log n)$
- Significant improvement if $k \ll n$

## Best Case: Equal Keys

- All records have same key
- Removemax becomes $O(1)$
- Total time: $O(n)$
- Best-case performance for identical values

## Exercise

If an array has 100 elements, what is the time complexity to find the 5 largest elements using Heapsort?
