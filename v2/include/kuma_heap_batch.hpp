#pragma once
// Library: https://github.com/facedolid/atcoder-headers

#include <vector>

namespace kuma_rt {
template<class Heap>
void append_checked_heap(Heap& heap, const std::vector<typename Heap::value_type>& values) {
    if (values.empty()) return;
    // A user comparator may throw while the heap is being rearranged.
    auto updated = heap;
    if constexpr (requires { updated.push_range(values); }) {
        updated.push_range(values);
    } else {
        for (const auto& value : values) updated.push(value);
    }
    heap.swap(updated);
}
} // namespace kuma_rt
