module;

#include "../includes.hpp"

export module Utils;

template <typename T>
concept PairLike = requires(T t) {
    t.first;
    t.second;
};

template <typename Out>
struct StaticCaster {
    template <typename In>
        requires requires(
            In&& value) { static_cast<Out>(std::forward<In>(value)); }
    [[nodiscard]] constexpr decltype(auto) operator()(In&& value) const
        noexcept(noexcept(static_cast<Out>(std::forward<In>(value)))) {
        return static_cast<Out>(std::forward<In>(value));
    }
};

export {
    template <typename Out>
    constexpr StaticCaster<Out> as{};

    template <typename Out, typename In>
    [[nodiscard]] constexpr Out asWeak(In&& source) {
        return Out{std::forward<In>(source)};
    }

    template <typename E>
        requires std::is_enum_v<E>
    [[nodiscard]] constexpr auto asNum(E e) noexcept {
        return std::to_underlying(e);
    }

    template <typename T>
        requires std::is_function_v<T>
    using fnPtr = std::add_pointer_t<T>;

    using u8    = uint8_t;
    using u16   = uint16_t;
    using u32   = uint32_t;
    using u64   = uint64_t;
    using usize = size_t;

    using i8    = int8_t;
    using i16   = int16_t;
    using i32   = int32_t;
    using i64   = int64_t;
    using isize = std::make_signed_t<size_t>;

    using f32 = float;
    using f64 = double;

    template <typename Variant, typename... Handlers>
    [[nodiscard]] constexpr decltype(auto) match(Variant&& v, Handlers&&... h) {
        return std::visit(makeVisitor{std::forward<Handlers>(h)...},
            std::forward<Variant>(v));
    }

    template <typename T, string::ConstexprString S>
    const T& getModSetting() {
        static T value = [] {
            constexpr std::string_view keyView(S.data(), S.size());
            listenForSettingChanges<T>(std::string(keyView),
                [](T newValue) { value = std::move(newValue); });
            return Mod::get()->getSettingValue<T>(keyView);
        }();
        return value;
    }

    template <auto... Values>
    struct StaticTuple {
        static constexpr size_t count = sizeof...(Values);
        static constexpr std::tuple values{Values...};

        template <size_t I>
        static constexpr auto get() {
            static_assert(I < count, "Out of bounds");
            return std::get<I>(values);
        }

        template <typename T>
        static constexpr auto get() {
            return std::get<T>(values);
        }

        template <typename Fn>
        static constexpr void forEach(Fn&& fn) {
            (fn(Values), ...);
        }
    };

    template <auto Items>
        requires(!Items.empty())
    struct Lookup {
        using Elem = std::ranges::range_value_t<decltype(Items)>;

        static constexpr auto rawFirst(const Elem& e) noexcept {
            if constexpr(PairLike<Elem>)
                return e.first;
            else
                return e;
        }

        static constexpr auto rawSecond(const Elem& e) noexcept {
            if constexpr(PairLike<Elem>)
                return e.second;
            else
                return e;
        }

        using ValueType = decltype(rawFirst(std::declval<Elem>()));

        static constexpr usize toIndex(auto val) noexcept {
            if constexpr(std::is_enum_v<decltype(val)>)
                return as<usize>(std::to_underlying(val));
            else
                return as<usize>(val);
        }

        static constexpr auto bits = [] {
            constexpr usize maxIdx = std::ranges::max(Items |
                std::views::transform(
                    [](const auto& item) { return toIndex(rawSecond(item)); }));

            std::bitset<maxIdx + 1> result;
            for(const auto& item : Items) {
                const usize low  = toIndex(rawFirst(item));
                const usize high = toIndex(rawSecond(item));
                for(usize i = low; i <= high; ++i)
                    result.set(i);
            }
            return result;
        }();

        template <typename T>
            requires(std::is_enum_v<ValueType>
                    ? std::same_as<T, ValueType>
                    : std::integral<T> && !std::same_as<T, bool>)
        static constexpr bool contains(T val) noexcept {
            const auto idx = toIndex(val);
            return idx < bits.size() && bits.test(idx);
        }
    };
}
