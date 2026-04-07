#include <chrono>
#include <cstdlib>
#include <iostream>
#include <vector>

static void generate_data(std::vector<int>& arr) {
    std::srand(42);
    for (auto& x : arr) {
        x = std::rand();
    }
}

static bool is_sorted_non_decreasing(const std::vector<int>& arr) {
    for (size_t i = 1; i < arr.size(); ++i) {
        if (arr[i] < arr[i - 1]) return false;
    }
    return true;
}

static void merge_ranges(int* arr, size_t l, size_t mid, size_t r, int* temp) {
    for (size_t i = l; i <= mid; ++i) {
        temp[i] = arr[i];
    }

    size_t i = l;
    size_t j = mid + 1;
    size_t k = l;

    while (i <= mid && j <= r) {
        if (temp[i] <= arr[j]) {
            arr[k++] = temp[i++];
        } else {
            arr[k++] = arr[j++];
        }
    }

    while (i <= mid) {
        arr[k++] = temp[i++];
    }
}

static void mergesort_seq(int* arr, size_t l, size_t r, int* temp) {
    if (l >= r) return;

    size_t mid = l + (r - l) / 2;
    mergesort_seq(arr, l, mid, temp);
    mergesort_seq(arr, mid + 1, r, temp);
    merge_ranges(arr, l, mid, r, temp);
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <n>\n";
        return 1;
    }

    size_t n = std::strtoull(argv[1], nullptr, 10);

    if (n == 0) {
        std::cerr << "0\n";
        std::cout << "sorted\n";
        return 0;
    }

    std::vector<int> arr(n);
    std::vector<int> temp(n);

    generate_data(arr);

    auto start = std::chrono::high_resolution_clock::now();
    mergesort_seq(arr.data(), 0, n - 1, temp.data());
    auto end = std::chrono::high_resolution_clock::now();

    std::chrono::duration<double> elapsed = end - start;

    std::cerr << elapsed.count() << '\n';
    std::cout << (is_sorted_non_decreasing(arr) ? "sorted\n" : "notok\n");

    return 0;
}