#include <print>
#include <vector>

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

void build_heap(std::vector<int> &A) {
  int n = static_cast<int>(A.size());
  for (int i = n / 2 - 1; i >= 0; --i) {
    sift_down(A, i, n - 1);
  }
}

void heapsort(std::vector<int> &A) {
  int n = static_cast<int>(A.size());
  if (n <= 1) {
    return;
  }

  build_heap(A);

  for (int i = n - 1; i > 0; --i) {
    std::swap(A[0], A[i]);
    sift_down(A, 0, i - 1);
  }
}

int main() {
  std::vector<int> data = {64, 34, 25, 12, 22, 11, 90};

  heapsort(data);

  for (int n : data) {
    std::println("{}", n);
  }
  return 0;
}
