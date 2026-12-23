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
    class Lookup {
        static constexpr usize toIdx(auto v) noexcept {
            if constexpr(std::is_enum_v<decltype(v)>)
                return as<usize>(asNum(v));
            else
                return as<usize>(v);
        }

        static constexpr auto bounds(const auto& item) noexcept {
            if constexpr(PairLike<decltype(item)>)
                return std::pair{toIdx(item.first), toIdx(item.second)};
            else
                return std::pair{toIdx(item), toIdx(item)};
        }

        static constexpr usize maxIdx = [] {
            usize max = 0;
            for(const auto& item : Items)
                max = std::max(max, bounds(item).second);
            return max;
        }();

        static constexpr auto words = [] {
            std::array<u64, maxIdx / 64 + 1> arr{};
            for(const auto& item : Items)
                for(auto [i, hi] = bounds(item); i <= hi; ++i)
                    arr[i / 64] |= u64{1} << (i % 64);
            return arr;
        }();

        using Elem  = std::ranges::range_value_t<decltype(Items)>;
        using Value = std::remove_cvref_t<typename decltype([] {
            if constexpr(PairLike<Elem>)
                return std::type_identity<
                    decltype(std::declval<Elem>().first)>{};
            else
                return std::type_identity<Elem>{};
        }())::type>;

    public:
        template <typename T>
            requires(std::is_enum_v<Value>
                    ? std::same_as<T, Value>
                    : std::integral<T> && !std::same_as<T, bool>)
        static constexpr bool contains(T val) noexcept {
            const auto idx = toIdx(val);
            return idx <= maxIdx && ((words[idx / 64] >> (idx % 64)) & 1) != 0;
        }
    };
}
