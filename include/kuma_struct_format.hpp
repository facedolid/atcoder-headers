#pragma once
// Formatting is selected only for programs that emit a whole structure.
#include <iomanip>
#include <limits>
#include <optional>
#include <ostream>
#include <ranges>
#include <string_view>
#include <tuple>
#include <type_traits>
#include <utility>
#include <variant>

namespace kuma_struct_format {
struct Probe {
    template<class Fields> void operator()(std::string_view, Fields&&) const;
};
template<class T> concept Described = requires(const T& value) { kuma_describe(value, Probe{}); };
template<class T> struct Optional : std::false_type {};
template<class T> struct Optional<std::optional<T>> : std::true_type {};
template<class T> struct Variant : std::false_type {};
template<class... T> struct Variant<std::variant<T...>> : std::true_type {};

template<class T, unsigned Depth = 0, bool IncludeRecords = true>
consteval bool describes_any() {
    using U = std::remove_cvref_t<T>;
    if constexpr (Described<U> && (IncludeRecords || !requires { typename U::kuma_gen_owned_record; })) return true;
    else if constexpr (Depth == 8) return false;
    else if constexpr (requires(const U& v) { kuma_fields(v); })
        return describes_any<decltype(kuma_fields(std::declval<const U&>())), Depth + 1, IncludeRecords>();
    else if constexpr (Optional<U>::value)
        return describes_any<typename U::value_type, Depth + 1, IncludeRecords>();
    else if constexpr (requires { std::tuple_size<U>::value; })
        return []<std::size_t... I>(std::index_sequence<I...>) {
            return (describes_any<std::tuple_element_t<I, U>, Depth + 1, IncludeRecords>() || ...);
        }(std::make_index_sequence<std::tuple_size_v<U>>{});
    else if constexpr (std::ranges::input_range<const U>)
        return describes_any<std::ranges::range_value_t<const U>, Depth + 1, IncludeRecords>();
    else return false;
}

class Writer {
    std::ostream& output;
    bool preview;
    std::size_t budget = 100;
    static constexpr std::size_t per_range = 24;

    template<class T>
    void write(const T& value, std::size_t depth) {
        using U = std::remove_cvref_t<T>;
        if (preview && depth > 8) { output << "..."; return; }
        if constexpr (Described<T>) {
            kuma_describe(value, [&](std::string_view type, auto fields) {
                output << type << '{';
                bool first = true;
                fields([&](std::string_view label, const auto& field) {
                    if (!first) output << ", ";
                    first = false;
                    output << label << '=';
                    write(field, depth + 1);
                });
                output << '}';
            });
        } else if constexpr (std::is_same_v<U, bool>) {
            output << (value ? "true" : "false");
        } else if constexpr (std::is_same_v<U, char>) {
            output << std::quoted(std::string_view(&value, 1), '\'');
        } else if constexpr (std::is_convertible_v<const T&, std::string_view>) {
            auto text = std::string_view(value);
            const bool truncated = preview && text.size() > 120;
            output << std::quoted(truncated ? text.substr(0, 120) : text);
            if (truncated) output << "...";
        } else if constexpr (Optional<U>::value) {
            if (value) write(*value, depth + 1);
            else output << "null";
        } else if constexpr (Variant<U>::value) {
            std::visit([&](const auto& item) { write(item, depth + 1); }, value);
        } else if constexpr (requires { std::tuple_size<U>::value; } && !std::ranges::range<const U>) {
            output << '(';
            bool first = true;
            std::apply([&](const auto&... fields) {
                auto emit = [&](const auto& field) {
                    if (!first) output << ", ";
                    first = false;
                    write(field, depth + 1);
                };
                (emit(fields), ...);
            }, value);
            output << ')';
        } else if constexpr (requires { kuma_fields(value); }) {
            write(kuma_fields(value), depth + 1);
        } else if constexpr (std::ranges::view<U> && !std::ranges::input_range<const T> && std::ranges::input_range<U>) {
            auto view = value;
            write_range(view, depth);
        } else if constexpr (std::ranges::input_range<const T>) {
            write_range(value, depth);
        } else if constexpr (std::is_floating_point_v<U>) {
            auto old = output.precision();
            output << std::setprecision(std::numeric_limits<U>::max_digits10) << value;
            output.precision(old);
        } else if constexpr (requires { output << value; }) {
            output << value;
        } else {
            output << "<unprintable>";
        }
    }

    template<std::ranges::input_range T>
    void write_range(T& value, std::size_t depth) {
            output << '[';
            std::size_t count = 0;
            const auto end = std::ranges::end(value);
            for (auto first = std::ranges::begin(value); first != end; ++first) {
                if (count != 0) output << ", ";
                if (preview && (count == per_range || budget == 0)) { output << "..."; break; }
                ++count;
                if (preview) --budget;
                if constexpr (std::is_same_v<std::ranges::range_value_t<T>, bool>)
                    write(static_cast<bool>(*first), depth + 1);
                else write(*first, depth + 1);
            }
            output << ']';
    }

public:
    Writer(std::ostream& out, bool bounded) : output(out), preview(bounded) {}
    template<class T> void operator()(const T& value) { write(value, 0); }
};

template<class T>
void write(std::ostream& output, const T& value, bool bounded) {
    Writer(output, bounded)(value);
}
}
