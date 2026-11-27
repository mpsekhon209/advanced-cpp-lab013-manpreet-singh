#include "project/sorting.h"

#include <algorithm>

std::vector<int> SortingAlgorithms::mergeSort(const std::vector<int>& values) {
    std::vector<int> sorted = values;
    mergeSortRecursive(sorted, 0, sorted.size());
    return sorted;
}

std::vector<int> SortingAlgorithms::quickSort(const std::vector<int>& values) {
    std::vector<int> sorted = values;
    quickSortRecursive(sorted, 0, sorted.size());
    return sorted;
}

bool SortingAlgorithms::isSorted(const std::vector<int>& values) {
    for (std::size_t i = 1; i < values.size(); ++i) {
        if (values[i - 1] > values[i]) {
            return false;
        }
    }
    return true;
}

void SortingAlgorithms::mergeSortRecursive(std::vector<int>& values, std::size_t left, std::size_t right) {
    if (right - left < 2) {
        return;
    }

    const std::size_t mid = left + (right - left) / 2;
    mergeSortRecursive(values, left, mid);
    mergeSortRecursive(values, mid, right);
    merge(values, left, mid, right);
}

void SortingAlgorithms::merge(std::vector<int>& values, std::size_t left, std::size_t mid, std::size_t right) {
    std::vector<int> merged;
    merged.reserve(right - left);

    std::size_t leftIndex = left;
    std::size_t rightIndex = mid;
    while (leftIndex < mid && rightIndex < right) {
        if (values[leftIndex] <= values[rightIndex]) {
            merged.push_back(values[leftIndex++]);
        } else {
            merged.push_back(values[rightIndex++]);
        }
    }

    merged.insert(merged.end(), values.begin() + leftIndex, values.begin() + mid);
    merged.insert(merged.end(), values.begin() + rightIndex, values.begin() + right);
    std::copy(merged.begin(), merged.end(), values.begin() + left);
}

void SortingAlgorithms::quickSortRecursive(std::vector<int>& values, std::size_t low, std::size_t high) {
    while (high - low > 1) {
        const auto equalRange = partition(values, low, high);
        const std::size_t leftSize = equalRange.first - low;
        const std::size_t rightSize = high - equalRange.second;

        if (leftSize < rightSize) {
            quickSortRecursive(values, low, equalRange.first);
            low = equalRange.second;
        } else {
            quickSortRecursive(values, equalRange.second, high);
            high = equalRange.first;
        }
    }
}

std::pair<std::size_t, std::size_t> SortingAlgorithms::partition(
    std::vector<int>& values, std::size_t low, std::size_t high) {
    const int first = values[low];
    const int middle = values[low + (high - low) / 2];
    const int last = values[high - 1];
    int pivot;
    if ((first <= middle && middle <= last) || (last <= middle && middle <= first)) {
        pivot = middle;
    } else if ((middle <= first && first <= last) || (last <= first && first <= middle)) {
        pivot = first;
    } else {
        pivot = last;
    }

    std::size_t less = low;
    std::size_t current = low;
    std::size_t greater = high;

    // Keep values below, equal to, and above the pivot in separate ranges.
    while (current < greater) {
        if (values[current] < pivot) {
            std::swap(values[less++], values[current++]);
        } else if (values[current] > pivot) {
            std::swap(values[current], values[--greater]);
        } else {
            ++current;
        }
    }
    return {less, greater};
}
