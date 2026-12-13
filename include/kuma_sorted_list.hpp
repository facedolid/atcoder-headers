#pragma once
// Library: https://github.com/facedolid/atcoder-headers

#include "ac.hpp"
#include <algorithm>
#include <concepts>
#include <cstddef>
#include <functional>
#include <iomanip>
#include <iterator>
#include <limits>
#include <memory>
#include <optional>
#include <ostream>
#include <ranges>
#include <stdexcept>
#include <string>
#include <tuple>
#include <type_traits>
#include <utility>
#include <vector>

#if __has_include(<ext/pb_ds/assoc_container.hpp>) && __has_include(<ext/pb_ds/tree_policy.hpp>)
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
#define KUMA_HAS_PBDS 1
#endif

namespace kuma_rt {

// A counted AVL tree supplies portable order statistics where PBDS is absent.
#ifndef KUMA_HAS_PBDS
template<class Key, class T> class SortedListFallbackTree {
    using Entry = std::pair<const Key, T>;
    struct Node {
        Entry item;
        Node* parent;
        std::unique_ptr<Node> left, right;
        std::size_t size = 1;
        int height = 1;
        Node(const Key& key, const T& value, Node* p) : item(key, value), parent(p) {}
    };
    using Link = std::unique_ptr<Node>;
    Link root_;

    static std::size_t size(const Link& node) { return node ? node->size : 0; }
    static int height(const Link& node) { return node ? node->height : 0; }
    static void set_parent(const Link& node, Node* parent) {
        if (node) node->parent = parent;
    }
    static void refresh(Node& node) {
        node.size = 1 + size(node.left) + size(node.right);
        node.height = 1 + std::max(height(node.left), height(node.right));
    }
    static void rotate_left(Link& link) {
        auto top = std::move(link->right);
        top->parent = link->parent;
        link->right = std::move(top->left);
        set_parent(link->right, link.get());
        link->parent = top.get();
        refresh(*link);
        top->left = std::move(link);
        refresh(*top);
        link = std::move(top);
    }
    static void rotate_right(Link& link) {
        auto top = std::move(link->left);
        top->parent = link->parent;
        link->left = std::move(top->right);
        set_parent(link->left, link.get());
        link->parent = top.get();
        refresh(*link);
        top->right = std::move(link);
        refresh(*top);
        link = std::move(top);
    }
    static void balance(Link& link) {
        if (!link) return;
        refresh(*link);
        if (height(link->left) - height(link->right) > 1) {
            if (height(link->left->left) < height(link->left->right)) rotate_left(link->left);
            rotate_right(link);
        } else if (height(link->right) - height(link->left) > 1) {
            if (height(link->right->right) < height(link->right->left)) rotate_right(link->right);
            rotate_left(link);
        }
    }
    static void insert_at(Link& link, Node* parent, const std::pair<Key, T>& item) {
        if (!link) {
            link = std::make_unique<Node>(item.first, item.second, parent);
            return;
        }
        auto less = std::less<Key>{};
        if (less(item.first, link->item.first)) insert_at(link->left, link.get(), item);
        else if (less(link->item.first, item.first)) insert_at(link->right, link.get(), item);
        else return;
        balance(link);
    }
    static Link extract_min(Link& link) {
        if (link->left) {
            auto min = extract_min(link->left);
            balance(link);
            return min;
        }
        auto min = std::move(link);
        link = std::move(min->right);
        set_parent(link, min->parent);
        return min;
    }
    static void erase_at(Link& link) {
        auto old = std::move(link);
        if (!old->left) link = std::move(old->right);
        else if (!old->right) link = std::move(old->left);
        else {
            // Move the successor node itself, never the stored key/value.
            link = extract_min(old->right);
            link->left = std::move(old->left);
            link->right = std::move(old->right);
            set_parent(link->left, link.get());
            set_parent(link->right, link.get());
        }
        set_parent(link, old->parent);
        balance(link);
    }
    Link& link_of(Node* node) {
        auto parent = node->parent;
        if (!parent) return root_;
        return parent->left.get() == node ? parent->left : parent->right;
    }
    static Link clone(const Link& from, Node* parent) {
        if (!from) return {};
        auto node = std::make_unique<Node>(from->item.first, from->item.second, parent);
        node->left = clone(from->left, node.get());
        node->right = clone(from->right, node.get());
        refresh(*node);
        return node;
    }
    static Node* first(Node* node) {
        while (node && node->left) node = node->left.get();
        return node;
    }
public:
    class const_iterator {
        Node* node_ = nullptr;
        friend class SortedListFallbackTree;
        explicit const_iterator(Node* node) : node_(node) {}
    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = Entry;
        using difference_type = std::ptrdiff_t;
        using pointer = const Entry*;
        using reference = const Entry&;
        const_iterator() = default;
        bool operator==(const const_iterator&) const = default;
        reference operator*() const { return node_->item; }
        pointer operator->() const { return &node_->item; }
        const_iterator& operator++() {
            if (node_->right) {
                node_ = first(node_->right.get());
            } else {
                auto node = node_;
                auto parent = node->parent;
                while (parent && parent->right.get() == node) {
                    node = parent;
                    parent = node->parent;
                }
                node_ = parent;
            }
            return *this;
        }
        const_iterator operator++(int) { auto old = *this; ++*this; return old; }
    };

    SortedListFallbackTree() = default;
    SortedListFallbackTree(const SortedListFallbackTree& other) : root_(clone(other.root_, nullptr)) {}
    SortedListFallbackTree& operator=(const SortedListFallbackTree& other) {
        if (this != &other) root_ = clone(other.root_, nullptr);
        return *this;
    }
    SortedListFallbackTree(SortedListFallbackTree&&) noexcept = default;
    SortedListFallbackTree& operator=(SortedListFallbackTree&&) noexcept = default;

    std::size_t size() const { return size(root_); }
    bool empty() const { return !root_; }
    const_iterator begin() const { return const_iterator(first(root_.get())); }
    const_iterator end() const { return const_iterator(nullptr); }
    const_iterator lower_bound(const Key& key) const {
        auto node = root_.get();
        Node* best = nullptr;
        auto less = std::less<Key>{};
        while (node) {
            if (less(node->item.first, key)) node = node->right.get();
            else { best = node; node = node->left.get(); }
        }
        return const_iterator(best);
    }
    void insert(const std::pair<Key, T>& item) { insert_at(root_, nullptr, item); }
    void erase(const_iterator it) {
        auto parent = it.node_->parent;
        erase_at(link_of(it.node_));
        while (parent) {
            auto upper = parent->parent;
            balance(link_of(parent));
            parent = upper;
        }
    }
    std::size_t order_of_key(const Key& key) const {
        std::size_t rank = 0;
        auto node = root_.get();
        auto less = std::less<Key>{};
        while (node) {
            if (less(node->item.first, key)) {
                rank += 1 + size(node->left);
                node = node->right.get();
            } else node = node->left.get();
        }
        return rank;
    }
    const_iterator find_by_order(std::size_t i) const {
        auto node = root_.get();
        while (node) {
            const auto partial = size(node->left);
            if (i == partial) return const_iterator(node);
            if (i < partial) node = node->left.get();
            else { i -= partial + 1; node = node->right.get(); }
        }
        return end();
    }
};
#endif

template<class T, class = void>
struct KumaOrderedValue : std::bool_constant<std::is_arithmetic_v<T> || std::is_same_v<T, ::i128> || std::is_same_v<T, ::u128>
                                             || std::is_same_v<T, std::string>> {};
template<class... T> struct KumaOrderedValue<std::tuple<T...>, void> : std::bool_constant<((!std::is_reference_v<T> && KumaOrderedValue<std::remove_cv_t<T>>::value) && ...)> {};
template<class A, class B> struct KumaOrderedValue<std::pair<A, B>, void> : std::bool_constant<!std::is_reference_v<A> && !std::is_reference_v<B> && KumaOrderedValue<std::remove_cv_t<A>>::value && KumaOrderedValue<std::remove_cv_t<B>>::value> {};
template<class T> struct KumaOrderedValue<T, std::void_t<typename T::kuma_gen_owned_record,
    typename T::kuma_gen_value_types, decltype(std::declval<const T&>().kuma_gen_value_fields())>> :
    KumaOrderedValue<typename T::kuma_gen_value_types> {};
// Capture only recursively checked owning values; the resulting copy has no borrowed fields.
template<class T> auto sorted_key_capture(const T& value) {
    using U = std::remove_cvref_t<T>;
    static_assert(KumaOrderedValue<U>::value,
                  "SortedList key captures must be supported owning ordered values");
    return U(value);
}

template<class T> struct KumaTupleValue : std::false_type {};
template<class... T> struct KumaTupleValue<std::tuple<T...>> : std::true_type {};
template<class A, class B> struct KumaTupleValue<std::pair<A, B>> : std::true_type {};

// Validate nested floating-point values before they participate in an ordering.
template<class V> V checked_ordered_value(V value) {
    ::ac_detail::validate_ordered_finite(value);
    return value;
}

template<class T>
void write_sorted_list_item(std::ostream& output, const T& value);

// Ordered multiset with indexed access; elements and copies are owned.
template<class T = long long, class K = T>
class SortedList {
    static_assert(KumaOrderedValue<T>::value, "SortedList value type is not supported");
    static_assert(KumaOrderedValue<K>::value, "SortedList key type is not supported");
    using Key = std::pair<K, unsigned long long>;
#ifdef KUMA_HAS_PBDS
    using Tree = __gnu_pbds::tree<Key, T, std::less<Key>,
        __gnu_pbds::rb_tree_tag, __gnu_pbds::tree_order_statistics_node_update>;
#else
    using Tree = SortedListFallbackTree<Key, T>;
#endif
    Tree values_;
    std::function<K(const T&)> key_;
    unsigned long long next_ = 0;
    template<class U> static T convert(U value) {
        if constexpr (std::is_same_v<T, bool>) {
            static_assert(std::is_same_v<U, bool>, "SortedList requires bool values");
            return value;
        } else if constexpr (std::is_integral_v<T>) {
            static_assert(std::is_integral_v<U> && !std::is_same_v<U, bool>, "SortedList requires integer values");
            if constexpr (std::is_same_v<T, U>) return value;
            else {
                if (!std::in_range<T>(value)) throw std::runtime_error("SortedList integer out of range");
                return static_cast<T>(value);
            }
        } else if constexpr (std::is_floating_point_v<T>) {
            static_assert(std::is_arithmetic_v<U> && !std::is_same_v<U, bool>, "SortedList requires numeric values");
            return checked_ordered_value(static_cast<T>(value));
        } else if constexpr (std::is_same_v<T, std::string>) {
            static_assert(std::is_convertible_v<U, std::string>, "SortedList requires string values");
            return std::string(value);
        } else {
            static_assert(std::is_same_v<T, U>, "SortedList tuple types must match");
            return checked_ordered_value(value);
        }
    }
    template<class U> static long long integer(U value) {
        if constexpr (std::same_as<U, i128> || std::same_as<U, u128>) {
            if constexpr (std::same_as<U, i128>)
                if (value < std::numeric_limits<long long>::min()) throw std::runtime_error("SortedList index out of range");
            if (value > std::numeric_limits<long long>::max()) throw std::runtime_error("SortedList index out of range");
        } else {
            static_assert(std::is_integral_v<U> && !std::is_same_v<U, bool>, "SortedList index must be integer");
            if (!std::in_range<long long>(value)) throw std::runtime_error("SortedList integer out of range");
        }
        return static_cast<long long>(value);
    }
    std::size_t index(long long i) const {
        const auto length = static_cast<i128>(values_.size());
        const i128 position = i < 0 ? length + i : i;
        if (position < 0 || position >= length) throw std::runtime_error("SortedList index out of range");
        return static_cast<std::size_t>(position);
    }
    bool erase_first(const T& x) {
        K key = checked_ordered_value(key_(x));
        auto it = values_.lower_bound({key, 0});
        for (; it != values_.end() && !(key < it->first.first) && !(it->first.first < key); ++it) {
            if (it->second == x) { values_.erase(it); return true; }
        }
        return false;
    }
public:
    SortedList() requires std::is_same_v<T, K> : key_([](const T& value) { return value; }) {}
    template<class U> explicit SortedList(const std::vector<U>& input) requires std::is_same_v<T, K> : SortedList() { for (std::size_t i = 0; i < input.size(); ++i) add(static_cast<U>(input[i])); }
    template<class U, class F> SortedList(const std::vector<U>& input, F key) : key_(std::move(key)) { for (std::size_t i = 0; i < input.size(); ++i) add(static_cast<U>(input[i])); }
    std::size_t size() const { return values_.size(); }
    bool empty() const { return values_.empty(); }
    auto values_view() const & {
        return std::ranges::subrange(values_.begin(), values_.end())
            | std::views::transform([](const auto& item) -> const T& { return item.second; });
    }
    auto values_view() const && = delete;

    std::vector<T> snapshot() const {
        std::vector<T> result;
        result.reserve(values_.size());
        for (const auto& item : values_) result.push_back(item.second);
        return result;
    }
    // Preview stored values in index order without calling the key or copying values.
    friend std::ostream& operator<<(std::ostream& output, const SortedList& list) {
        const auto shown = std::min<std::size_t>(list.size(), 100);
        auto it = list.values_.begin();
        output.put('[');
        for (std::size_t i = 0; i < shown; ++i, ++it) {
            if (i > 0) output << ", ";
            write_sorted_list_item(output, it->second);
        }
        if (shown < list.size()) output << ", ...";
        return output << ']';
    }
    template<class U> void add(U value) {
        T x = convert(value);
        if (next_ == std::numeric_limits<unsigned long long>::max()) throw std::runtime_error("SortedList insertion counter exhausted");
        K key = checked_ordered_value(key_(x));
        values_.insert({{std::move(key), next_++}, x});
    }
    template<class U> long long bisect_left(U x) const { return static_cast<long long>(values_.order_of_key({checked_ordered_value(key_(convert(x))), 0})); }
    template<class U> long long bisect_right(U x) const { return static_cast<long long>(values_.order_of_key({checked_ordered_value(key_(convert(x))), std::numeric_limits<unsigned long long>::max()})); }
    template<class U> T operator[](U i) const { return values_.find_by_order(index(integer(i)))->second; }
    template<class U> bool discard(U value) { return erase_first(convert(value)); }
    template<class U> void remove(U value) {
        if (!erase_first(convert(value))) throw std::runtime_error("SortedList value not found");
    }
    template<class U> requires ((std::integral<U> && !std::same_as<U, bool>)
                                || std::same_as<U, i128> || std::same_as<U, u128>)
    std::optional<T> try_kth(U i) const {
        if constexpr (std::numeric_limits<U>::is_signed) {
            if (i < 0) return std::nullopt;
        }
        if constexpr (std::numeric_limits<U>::digits > std::numeric_limits<std::size_t>::digits) {
            if (i > static_cast<U>(std::numeric_limits<std::size_t>::max())) return std::nullopt;
        }
        const auto k = static_cast<std::size_t>(i);
        if (k >= values_.size()) return std::nullopt;
        return values_.find_by_order(k)->second;
    }
    T pop() { return pop(-1); }
    template<class U> T pop(U i) {
        auto it = values_.find_by_order(index(integer(i)));
        T value = it->second;
        values_.erase(it);
        return value;
    }
};
template<class T> SortedList(const std::vector<T>&) -> SortedList<T>;
template<class T, class F> SortedList(const std::vector<T>&, F) -> SortedList<T, std::remove_cvref_t<std::invoke_result_t<F, const T&>>>;

template<class T, class R, class P>
auto sorted_named_key(const std::vector<T>& values, R (*function)(P)) {
    constexpr bool matching = std::is_same_v<T, std::remove_cvref_t<P>>;
    constexpr bool valid_result = KumaOrderedValue<R>::value;
    static_assert(matching, "Kuma named key parameter must match the SortedList element type");
    static_assert(valid_result, "Kuma named key return type must be a supported owning ordered value");
    if constexpr (matching && valid_result) return SortedList<T, R>(values, function);
    else return SortedList<T>{};
}

template<class T>
void write_scalar_value(std::ostream& output, const T& value) {
    using U = std::remove_cvref_t<T>;
    if constexpr (std::is_same_v<U, bool> || std::is_same_v<U, std::vector<bool>::reference>) {
        output << (static_cast<bool>(value) ? "true" : "false");
    } else if constexpr (std::is_floating_point_v<U>) {
        const auto previous_precision = output.precision();
        try {
            output << std::setprecision(std::numeric_limits<U>::max_digits10) << value;
        } catch (...) {
            output.precision(previous_precision);
            throw;
        }
        output.precision(previous_precision);
    } else {
        output << value;
    }
}

// Keep each composite element distinct; the regular writer flattens tuples.
template<class T>
void write_sorted_list_item(std::ostream& output, const T& value) {
    if constexpr (requires { value.kuma_gen_value_fields(); }) {
        write_sorted_list_item(output, value.kuma_gen_value_fields());
    } else if constexpr (KumaTupleValue<std::remove_cvref_t<T>>::value) {
        output.put('(');
        bool first = true;
        std::apply([&](const auto&... fields) {
            auto emit = [&](const auto& field) {
                if (!first) output << ", ";
                first = false;
                write_sorted_list_item(output, field);
            };
            (emit(fields), ...);
        }, value);
        output.put(')');
    } else {
        write_scalar_value(output, value);
    }
}

} // namespace kuma_rt
