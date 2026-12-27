#pragma once 

#include <array>
#include <cmath>
#include <concepts>
#include <cstddef>
#include <span>
#include <type_traits>
#include <utility>
#include <core/massert.hpp>

#include "common.hpp"

namespace bmath {

template<typename T, std::size_t...Ds>
class Tensor {
public:
    using value_type = T;
    using tensor_type = Tensor<T, Ds...>;

    static constexpr std::array<std::size_t, sizeof...(Ds)> Dims = {Ds...};
    static constexpr std::size_t TotalSize = (1 * ... * Ds);

    template <bool IsConst, std::size_t FirstDim, std::size_t...RestDims>
    struct TensorView {
        using Ptr = std::conditional_t<IsConst, const T*, T*>;
        using Ref = std::conditional_t<IsConst, const T&, T&>;

        Ptr data;

        constexpr decltype(auto) operator[](std::size_t idx) const {
            massert(idx < FirstDim, "Index out of bounds in Tensor");
            if constexpr (sizeof...(RestDims) == 0) {
                return static_cast<Ref>(data[idx]);
            } else {
                constexpr std::size_t stride = (RestDims * ...);
                return TensorView<IsConst, RestDims...>{data + idx * stride};
            }
        }
    };

protected:
    static_assert(((Ds > 0) && ...), "Matrix dimensions must be strictly positive");

    std::array<T, TotalSize> m_Data{};

public:
    constexpr Tensor() = default;

    constexpr explicit Tensor(const std::array<T, TotalSize>& data) : m_Data(data) {}

    template<typename... Args>
        requires (sizeof...(Args) == TotalSize && sizeof...(Args) > 1 && (std::is_convertible_v<Args, T> && ...))
    constexpr explicit Tensor(Args&&... args)
        : m_Data{static_cast<T>(std::forward<Args>(args))...} {}

    constexpr explicit Tensor(const T& fill_value) {
        m_Data.fill(fill_value);
    }

    constexpr decltype(auto) operator[](std::size_t i) {
        return TensorView<false, Ds...>(m_Data.data())[i];
    }

    constexpr decltype(auto) operator[](std::size_t i) const {
        return TensorView<true, Ds...>(m_Data.data())[i];
    }

    constexpr T* data() noexcept { return m_Data.data(); }
    constexpr const T* data() const noexcept { return m_Data.data(); }

    // ===== Tensor x Tensor operations =====
    template<typename Self>
    constexpr Self& operator+=(this Self& self, const Tensor<T, Ds...>& t) {
        for (std::size_t i = 0; i < TotalSize; ++i)
            self.data()[i] += t.data()[i];
        return self;
    }

    template<typename Self>
    constexpr Self& operator-=(this Self& self, const Tensor<T, Ds...>& t) {
        for (std::size_t i = 0; i < TotalSize; ++i)
            self.data()[i] -= t.data()[i];
        return self;
    }

    template<typename Self>
    constexpr Self& operator^=(this Self& self, const Tensor<T, Ds...>& t) {
        for (std::size_t i = 0; i < TotalSize; ++i)
            self.data()[i] *= t.data()[i];
        return self;
    }

    template<typename Self>
    constexpr Self& operator/=(this Self& self, const Tensor<T, Ds...>& t) {
        for (std::size_t i = 0; i < TotalSize; ++i)
            self.data()[i] /= t.data()[i];
        return self;
    }

    // ===== Tensor x Scalar operations =====
    template<typename Self>
    constexpr Self& operator+=(this Self& self, const T& v) {
        for (std::size_t i = 0; i < TotalSize; ++i)
            self.data()[i] += v;
        return self;
    }

    template<typename Self>
    constexpr Self& operator-=(this Self& self, const T& v) {
        for (std::size_t i = 0; i < TotalSize; ++i)
            self.data()[i] -= v;
        return self;
    }

    template<typename Self>
    constexpr Self& operator*=(this Self& self, const T& v) {
        for (std::size_t i = 0; i < TotalSize; ++i)
            self.data()[i] *= v;
        return self;
    }

    template<typename Self>
    constexpr Self& operator/=(this Self& self, const T& v) {
        for (std::size_t i = 0; i < TotalSize; ++i)
            self.data()[i] /= v;
        return self;
    }

    template<typename Self>
    constexpr Self operator-(this const Self& self) {
        Self result{};
        for (std::size_t i = 0; i < TotalSize; ++i)
            result.data()[i] = -self.data()[i];
        return result;
    }

    friend constexpr bool operator==(const Tensor<T, Ds...>& a, const Tensor<T, Ds...>& b) noexcept {
        return a.m_Data == b.m_Data;
    }

    static constexpr Tensor<T, Ds...> random(T min = static_cast<T>(0), T max = static_cast<T>(1)) {
        Tensor<T, Ds...> tensor;

        for (auto& val : tensor.m_Data) {
            val = bmath::random<T>(min, max);
        }

        return tensor;
    }

    constexpr bool near_zero() const {
        bool result = true;
        auto s = 1e-8;
        for (const auto el : m_Data) {
            result = result && (std::fabs(el) < s);
        }
        return result;
    }
};

namespace detail {

template<typename T, std::size_t... Ds>
void is_tensor_helper(const Tensor<T, Ds...>&);

template<typename Derived>
concept TensorDerived = requires(const Derived& d) {
    is_tensor_helper(d);
};

template<typename A, typename B>
concept CompatibleTensors =
    TensorDerived<A> && TensorDerived<B> &&
    std::same_as<typename A::tensor_type, typename B::tensor_type> &&
    (std::derived_from<A, B> || std::derived_from<B, A>);

} // namespace detail

// ===== Binary Arithmetic Operators (preserve derived type: Tensor / Matrix / Vector) =====

template<typename A, typename B>
    requires detail::CompatibleTensors<A, B>
constexpr auto operator+(const A& a, const B& b) {
    using Result = std::conditional_t<std::derived_from<A, B>, A, B>;
    Result res(a);
    res += b;
    return res;
}

template<typename A, typename B>
    requires detail::CompatibleTensors<A, B>
constexpr auto operator-(const A& a, const B& b) {
    using Result = std::conditional_t<std::derived_from<A, B>, A, B>;
    Result res(a);
    res -= b;
    return res;
}

template<typename A, typename B>
    requires detail::CompatibleTensors<A, B>
constexpr auto operator^(const A& a, const B& b) {
    using Result = std::conditional_t<std::derived_from<A, B>, A, B>;
    Result res(a);
    res ^= b;
    return res;
}

template<typename A, typename B>
    requires detail::CompatibleTensors<A, B>
constexpr auto operator/(const A& a, const B& b) {
    using Result = std::conditional_t<std::derived_from<A, B>, A, B>;
    Result res(a);
    res /= b;
    return res;
}

// ===== Binary Arithmetic Operators with Scalar =====

template<detail::TensorDerived Derived>
constexpr Derived operator+(Derived a, const typename Derived::value_type& v) {
    a += v;
    return a;
}

template<detail::TensorDerived Derived>
constexpr Derived operator+(const typename Derived::value_type& v, Derived a) {
    a += v;
    return a;
}

template<detail::TensorDerived Derived>
constexpr Derived operator-(Derived a, const typename Derived::value_type& v) {
    a -= v;
    return a;
}

template<detail::TensorDerived Derived>
constexpr Derived operator-(const typename Derived::value_type& v, const Derived& a) {
    Derived result{};
    for (std::size_t i = 0; i < Derived::TotalSize; ++i)
        result.data()[i] = v - a.data()[i];
    return result;
}

template<detail::TensorDerived Derived>
constexpr Derived operator*(Derived a, const typename Derived::value_type& v) {
    a *= v;
    return a;
}

template<detail::TensorDerived Derived>
constexpr Derived operator*(const typename Derived::value_type& v, Derived a) {
    a *= v;
    return a;
}

template<detail::TensorDerived Derived>
constexpr Derived operator/(Derived a, const typename Derived::value_type& v) {
    a /= v;
    return a;
}

template<detail::TensorDerived Derived>
constexpr Derived operator/(const typename Derived::value_type& v, const Derived& a) {
    Derived result{};
    for (std::size_t i = 0; i < Derived::TotalSize; ++i)
        result.data()[i] = v / a.data()[i];
    return result;
}

} // namespace bmath
