#pragma once
// Library: https://github.com/facedolid/atcoder-headers

#include "ac.hpp"

namespace ac_detail::algorithm {

inline double hash_size_limit() {
    // The exclusive size_t limit is exactly representable as double.
    return std::ldexp(1.0, std::numeric_limits<std::size_t>::digits);
}

inline double hash_bucket_demand(std::size_t elements, float factor) {
#ifdef _LIBCPP_VERSION
    return static_cast<float>(elements) / factor;
#else
    return static_cast<double>(elements) / factor;
#endif
}

template<class C>
std::size_t checked_hash_bucket_count(const C& table, double buckets) {
    if (!(buckets >= 0.0 && buckets < hash_size_limit())
            || static_cast<std::size_t>(buckets) > table.max_bucket_count())
        throw std::length_error("hash table: required bucket count exceeds max_bucket_count");
    return static_cast<std::size_t>(buckets);
}

inline void check_hash_resize_threshold(std::size_t buckets, double factor) {
    if (!(static_cast<double>(buckets) * factor < hash_size_limit()))
        throw std::length_error("hash table: load factor makes the resize threshold too large");
}

template<class C>
void check_hash_rehash_threshold(const C& table, std::size_t requested) {
    const double factor = table.max_load_factor();
#ifdef __GLIBCXX__
    // Standard libstdc++ hash containers use the prime policy. Find the
    // rounded bucket count using factor 1, so the prediction itself is safe.
    const auto buckets = std::__detail::_Prime_rehash_policy{}._M_next_bkt(requested);
#else
    const auto buckets = table.max_bucket_count();
#endif
    check_hash_resize_threshold(buckets, factor);
}

template<class C>
void checked_hash_set_load_factor(C& table, double requested) {
    if (!(requested > 0.0 && requested <= std::numeric_limits<float>::max()))
        throw std::invalid_argument("hash table: load factor must be finite and positive as float");
    const float factor = static_cast<float>(requested);
    if (factor == 0.0F)
        throw std::invalid_argument("hash table: load factor rounds to zero");
    check_hash_resize_threshold(table.bucket_count(), factor);
    table.max_load_factor(factor);
}

template<class C>
std::size_t checked_hash_bucket_requirement(const C& table, std::size_t requested_elements) {
    if (table.size() == std::numeric_limits<std::size_t>::max())
        throw std::length_error("hash table: size exceeds rehash limit");
    // libstdc++ rehash also reserves enough buckets for the next element.
    const auto elements = std::max(requested_elements, table.size() + 1);
    return checked_hash_bucket_count(table, std::ceil(hash_bucket_demand(elements, table.max_load_factor())));
}

template<class C, class Count>
void checked_hash_reserve(C& table, Count count) {
    if (count < 0 || static_cast<u128>(count) > std::numeric_limits<std::size_t>::max())
        throw std::out_of_range("hash table: invalid capacity");
    const auto elements = static_cast<std::size_t>(count);
    if (elements > table.max_size())
        throw std::length_error("hash table: capacity exceeds max_size");
    check_hash_rehash_threshold(table, checked_hash_bucket_requirement(table, elements));
    table.reserve(elements);
}

template<class C>
void checked_hash_rehash(C& table, std::size_t buckets) {
    check_hash_rehash_threshold(table, std::max(buckets, checked_hash_bucket_requirement(table, 0)));
    table.rehash(buckets);
}

template<class C>
void check_hash_growth(const C& table, std::size_t added) {
    if (added == 0) return;
    if (added > table.max_size() - table.size())
        throw std::length_error("hash table: capacity exceeds max_size");
    const float factor = table.max_load_factor();
    const auto elements = table.size() + added;
#ifdef __GLIBCXX__
    // The initial growth policy (also after changing the load factor) uses
    // a minimum of 11 elements and may add one to the rounded bucket count.
    const double demand = hash_bucket_demand(std::max<std::size_t>(elements, 11), factor);
    const auto requested = checked_hash_bucket_count(table, std::floor(demand) + 1);
    const auto current = table.bucket_count();
    if (demand >= static_cast<double>(current)) {
        // In a batch, a later growth can double any preceding bucket count
        // that fell below the demand for the batch's last insertion.
        const auto previous = added == 1 ? current : requested;
        if (previous > std::numeric_limits<std::size_t>::max() / 2)
            throw std::length_error("hash table: automatic bucket growth exceeds size_t");
        const auto doubled = previous * 2;
        check_hash_rehash_threshold(table, std::max(requested, doubled));
    }
#else
    const auto requested = checked_hash_bucket_count(table, std::ceil(hash_bucket_demand(elements, factor)));
    if (requested > table.bucket_count()) check_hash_rehash_threshold(table, requested);
#endif
}

template<bool Unique, class C>
void check_hash_key_growth(const C& table, const typename C::key_type& key) {
    if (table.max_load_factor() == 1.0F) return;
    if constexpr (Unique) {
        if (table.contains(key)) return;
    }
    check_hash_growth(table, 1);
}

template<class C, class Entry>
const auto& hash_entry_key(const Entry& entry) {
    if constexpr (requires { typename C::mapped_type; }) return entry.first;
    else return entry;
}

template<bool Unique, class C, class Entries>
void check_hash_batch_growth(const C& table, const Entries& entries) {
    if (table.max_load_factor() == 1.0F) return;
    if constexpr (Unique) {
        std::unordered_set<typename C::key_type, typename C::hasher, typename C::key_equal>
            new_keys(0, table.hash_function(), table.key_eq());
        for (const auto& entry : entries) {
            const auto& key = hash_entry_key<C>(entry);
            if (!table.contains(key)) new_keys.insert(key);
        }
        check_hash_growth(table, new_keys.size());
    } else {
        check_hash_growth(table, entries.size());
    }
}

template<bool Unique, class C, class Other>
void check_hash_merge_growth(const C& table, const Other& source) {
    if (table.max_load_factor() == 1.0F || source.empty()) return;
    if constexpr (Unique) {
        if (std::ranges::all_of(source, [&](const auto& item) { return table.contains(hash_entry_key<C>(item)); }))
            return;
    }
    // Native merge may size the new bucket array from the source's size.
    check_hash_growth(table, source.size());
    check_hash_rehash_threshold(table, checked_hash_bucket_requirement(table, table.size() + source.size()));
}

} // namespace ac_detail::algorithm
