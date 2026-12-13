#pragma once
// Library: https://github.com/facedolid/atcoder-headers

#include <concepts>
#include <cstddef>
#include <functional>
#include <iterator>
#include <memory>
#include <optional>
#include <ostream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <tuple>
#include <type_traits>
#include <utility>
#include <vector>

namespace kuma_rt {

// Implicit assignment for a result that is not a compile-time constant.
template<class Result, class Acc>
inline constexpr bool implicit_fold_assignment = std::same_as<Result, Acc>
    || (std::same_as<Result, int> && std::same_as<Acc, long long>)
    || ((std::same_as<Result, int> || std::same_as<Result, long long>) && std::same_as<Acc, double>);

template<class K>
concept WindowsWidth = std::same_as<K, int> || std::same_as<K, long> || std::same_as<K, long long>
    || std::same_as<K, unsigned int> || std::same_as<K, unsigned long> || std::same_as<K, unsigned long long>;

template<class K>
concept SequenceWidth = WindowsWidth<K> || std::same_as<K, __int128> || std::same_as<K, unsigned __int128>;

template<class T>
struct WindowModulus {
    void check() const {}
    void validate(const auto&) const {}
};

// One immutable snapshot for all windows. A row owns its share independently
// of the outer view; iterators borrow their respective view or row.
template<class C>
class WindowsView {
    std::shared_ptr<const C> values_;
    unsigned __int128 width_ = 0;
    std::optional<std::vector<std::size_t>> selected_;
    using Modulus = WindowModulus<typename C::value_type>;
    [[no_unique_address]] Modulus modulus_;

    WindowsView(std::shared_ptr<const C> values, unsigned __int128 width, Modulus modulus)
        : values_(std::move(values)), width_(width), selected_(std::in_place), modulus_(modulus) {}
    std::size_t offset(std::size_t i) const { return selected_ ? (*selected_)[i] : i; }

public:
    class Row {
        friend class WindowsView;
        std::shared_ptr<const C> values_;
        std::size_t first_;
        std::size_t width_;
        [[no_unique_address]] Modulus modulus_;
        Row(const std::shared_ptr<const C>& values, std::size_t first, std::size_t width, Modulus modulus)
            : values_(values), first_(first), width_(width), modulus_(modulus) {}
    public:
        using value_type = typename C::value_type;
        using kuma_window_source = C;
        std::size_t size() const { modulus_.check(); return values_ ? width_ : 0; }
        // A const std::vector<bool> returns bool rather than a proxy here.
        typename C::const_reference operator[](std::size_t i) const & {
            modulus_.check();
            return (*values_)[first_ + i];
        }
        value_type operator[](std::size_t i) const && {
            modulus_.check();
            return (*values_)[first_ + i];
        }
        typename C::const_iterator begin() const & {
            modulus_.check();
            return values_ ? values_->cbegin() + first_ : typename C::const_iterator{};
        }
        auto begin() const && = delete;
        typename C::const_iterator end() const & {
            modulus_.check();
            return values_ ? values_->cbegin() + first_ + width_ : typename C::const_iterator{};
        }
        auto end() const && = delete;

        friend std::ostream& operator<<(std::ostream& out, const Row& row)
            requires std::same_as<C, std::string> {
            if (!row.values_) return out;
            return out << std::string_view(*row.values_).substr(row.first_, row.width_);
        }
        // ac.hpp's native print uses ADL before its generic range formatter.
        friend void write_item(std::ostream& out, const Row& row)
            requires std::same_as<C, std::string> {
            out << row;
        }
    };

    using value_type = Row;

    template<class R, SequenceWidth K>
        requires std::same_as<std::remove_cvref_t<R>, C>
    explicit WindowsView(R&& values, K width) {
        if (width <= 0) throw std::runtime_error("windows: width must be positive");
        modulus_.validate(values);
        width_ = static_cast<unsigned __int128>(width);
        if (width_ > values.size()) return;
        values_ = std::make_shared<const C>(std::forward<R>(values));
    }

    std::size_t size() const {
        modulus_.check();
        if (selected_) return selected_->size();
        return values_ ? values_->size() - static_cast<std::size_t>(width_) + 1 : 0;
    }
    Row operator[](std::size_t i) const {
        modulus_.check();
        return Row(values_, offset(i), static_cast<std::size_t>(width_), modulus_);
    }

    struct Iterator {
        using value_type = Row;
        using difference_type = std::ptrdiff_t;
        using iterator_concept = std::input_iterator_tag;
        const WindowsView* view;
        std::size_t index;
        Row operator*() const { return (*view)[index]; }
        Iterator& operator++() { ++index; return *this; }
        void operator++(int) { ++*this; }
        bool operator==(std::default_sentinel_t) const { return index == view->size(); }
    };
    Iterator begin() const & { modulus_.check(); return {this, 0}; }
    Iterator begin() const && = delete;
    std::default_sentinel_t end() const { return {}; }

    template<class F>
    auto map(F&& callback) const {
        using Out = std::remove_cvref_t<std::invoke_result_t<F&, const Row&>>;
        std::vector<Out> result;
        result.reserve(size());
        for (const auto& row : *this) result.emplace_back(std::invoke(callback, row));
        return result;
    }

    template<class F>
    WindowsView filter(F&& callback) const {
        WindowsView result(values_, width_, modulus_);
        for (std::size_t i = 0; i < size(); ++i) {
            if (const auto row = (*this)[i]; std::invoke(callback, row))
                result.selected_->push_back(offset(i));
        }
        return result;
    }

    template<class F, class Acc>
    Acc reduce_rows(F callback, Acc initial) const {
        using Result = std::invoke_result_t<F&, Acc&&, const Row&>;
        static_assert(implicit_fold_assignment<Result, Acc>,
                      "windows.reduce: callback result must match the seed type or widen implicitly");
        if constexpr (implicit_fold_assignment<Result, Acc>)
            for (const auto& row : *this)
                initial = static_cast<Acc>(std::invoke(callback, std::move(initial), row));
        return initial;
    }

    template<std::size_t Arity>
    void validate_binding_count() const {
        modulus_.check();
        if (Arity != width_) throw std::runtime_error("windows: width must match binding count");
    }

    template<std::size_t Arity, class F, class Acc>
    Acc reduce_fields(F&& callback, Acc initial) const {
        if (Arity != width_) throw std::runtime_error("windows: width must match callback arity");
        for (const auto& row : *this) {
            [&]<std::size_t... I>(std::index_sequence<I...>) {
                using Result = decltype(std::invoke(callback, std::move(initial), row[I]...));
                static_assert(implicit_fold_assignment<Result, Acc>,
                              "windows.reduce: callback result must match the seed type or widen implicitly");
                if constexpr (implicit_fold_assignment<Result, Acc>)
                    initial = static_cast<Acc>(std::invoke(callback, std::move(initial), row[I]...));
            }(std::make_index_sequence<Arity>{});
        }
        return initial;
    }

    template<std::size_t Arity, bool Filter, class F>
    auto row_fields(F&& callback) const {
        if (Arity != width_) throw std::runtime_error("windows: width must match callback arity");
        auto expand = [&callback](const Row& row) {
            return [&]<std::size_t... I>(std::index_sequence<I...>) {
                return std::invoke(callback, row[I]...);
            }(std::make_index_sequence<Arity>{});
        };
        if constexpr (Filter) return filter(expand);
        else return map(expand);
    }
};

template<class T> inline constexpr bool is_stock_windows_view = false;
template<class C> inline constexpr bool is_stock_windows_view<WindowsView<C>> = true;

template<std::size_t Arity, class R>
decltype(auto) validate_window_binding_range(R&& range) {
    if constexpr (is_stock_windows_view<std::remove_cvref_t<R>>)
        range.template validate_binding_count<Arity>();
    return std::forward<R>(range);
}

template<class Row>
concept StockWindowRow = requires { typename Row::kuma_window_source; }
    && std::same_as<Row, typename WindowsView<typename Row::kuma_window_source>::Row>;

template<std::size_t Arity, class K>
K checked_window_binding_width(K width) {
    if (width <= 0) throw std::runtime_error("windows: width must be positive");
    if (static_cast<unsigned __int128>(width) != Arity) throw std::runtime_error("windows: width must match binding count");
    return width;
}

template<std::size_t Arity, class Row>
void check_window_binding(const Row& row) {
    if constexpr (StockWindowRow<Row>) {
        if (row.size() != Arity) throw std::runtime_error("windows: width must match binding count");
    }
}

template<std::size_t Arity, class Row>
decltype(auto) window_binding_values(Row&& row) {
    if constexpr (StockWindowRow<std::remove_cvref_t<Row>>) {
        check_window_binding<Arity>(row);
        return [&]<std::size_t... I>(std::index_sequence<I...>) {
            return std::tuple<std::remove_cvref_t<decltype(row[I])>...>{row[I]...};
        }(std::make_index_sequence<Arity>{});
    } else {
        // Native rows keep normal C++ structured binding, including
        // aggregate or tuple-like types that do not use std::get.
        return std::forward<Row>(row);
    }
}

template<std::size_t I, class Row>
decltype(auto) window_binding_element(Row& row) {
    if constexpr (StockWindowRow<std::remove_cvref_t<Row>>) return row[I];
    else return std::get<I>(row);
}

} // namespace kuma_rt
