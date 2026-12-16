#ifndef GEODE_RESULT_HPP
#define GEODE_RESULT_HPP

#include <concepts>
#include <exception>
#include <optional>
#include <sstream>
#include <stdexcept>
#include <string>
#include <tuple>
#include <type_traits>
#include <utility>
#include <variant>
#include <functional>

#if !defined(GEODE_CONCAT)
    #define GEODE_CONCAT2(x, y) x##y
    #define GEODE_CONCAT(x, y) GEODE_CONCAT2(x, y)
#endif

#if !defined(GEODE_UNWRAP_BASE)
    // Use gcc's scope expression feature, which makes this macro
    // really nice to use. Unfortunately not available on MSVC
    #if defined(__GNUC__) || defined(__clang__)
        #define GEODE_UNWRAP_BASE(Return_, ...)                                            \
            ({                                                                             \
                auto GEODE_CONCAT(res, __LINE__) = __VA_ARGS__;                            \
                if (GEODE_CONCAT(res, __LINE__).isErr())                                   \
                    Return_ std::move(GEODE_CONCAT(res, __LINE__)).asErr();                \
                std::move(GEODE_CONCAT(res, __LINE__)).asOk().unwrapVoidSafe();            \
            })
    #else
        #define GEODE_UNWRAP_BASE(Return_, ...) \
            if (auto res = __VA_ARGS__; res.isErr()) Return_ std::move(res).asErr()
    #endif
#endif

#if !defined(GEODE_UNWRAP_INTO_BASE)
    #define GEODE_UNWRAP_INTO_BASE(Return_, variable, ...)                         \
        auto GEODE_CONCAT(res, __LINE__) = __VA_ARGS__;                            \
        if (GEODE_CONCAT(res, __LINE__).isErr())                                   \
            Return_ std::move(GEODE_CONCAT(res, __LINE__)).asErr();                \
        variable = std::move(GEODE_CONCAT(res, __LINE__)).asOk().unwrapVoidSafe()
#endif

#if !defined(GEODE_UNWRAP)
    #define GEODE_UNWRAP(...) GEODE_UNWRAP_BASE(return, __VA_ARGS__)
#endif

#if !defined(GEODE_UNWRAP_INTO)
    #define GEODE_UNWRAP_INTO(variable, ...) GEODE_UNWRAP_INTO_BASE(return, variable, __VA_ARGS__)
#endif

#if !defined(GEODE_CO_UNWRAP)
    #define GEODE_CO_UNWRAP(...) GEODE_UNWRAP_BASE(co_return, __VA_ARGS__)
#endif

#if !defined(GEODE_CO_UNWRAP_INTO)
    #define GEODE_CO_UNWRAP_INTO(variable, ...) GEODE_UNWRAP_INTO_BASE(co_return, variable, __VA_ARGS__)
#endif

#if !defined(GEODE_UNWRAP_IF_OK)
    #define GEODE_UNWRAP_IF_OK(variable, ...)                                                              \
        auto [variable, GEODE_CONCAT(res, __LINE__)] = std::make_pair(                                     \
            geode::impl::ResultOkTypeVoidSafe<std::remove_cvref_t<decltype(__VA_ARGS__)>>{}, (__VA_ARGS__) \
        );                                                                                                 \
        GEODE_CONCAT(res, __LINE__).isOk() &&                                                              \
            (variable = std::move(GEODE_CONCAT(res, __LINE__)).asOk().unwrapVoidSafe(), true)
#endif

#if !defined(GEODE_UNWRAP_INTO_IF_OK)
    #define GEODE_UNWRAP_INTO_IF_OK(variable, ...)        \
        auto GEODE_CONCAT(res, __LINE__) = (__VA_ARGS__); \
        GEODE_CONCAT(res, __LINE__).isOk() &&             \
            (variable = std::move(GEODE_CONCAT(res, __LINE__)).asOk().unwrapVoidSafe(), true)
#endif

#if !defined(GEODE_UNWRAP_IF_ERR)
    #define GEODE_UNWRAP_IF_ERR(variable, ...)                                                              \
        auto [variable, GEODE_CONCAT(res, __LINE__)] = std::make_pair(                                      \
            geode::impl::ResultErrTypeVoidSafe<std::remove_cvref_t<decltype(__VA_ARGS__)>>{}, (__VA_ARGS__) \
        );                                                                                                  \
        GEODE_CONCAT(res, __LINE__).isErr() &&                                                              \
            (variable = std::move(GEODE_CONCAT(res, __LINE__)).asErr().unwrapVoidSafe(), true)
#endif

#if !defined(GEODE_UNWRAP_INTO_IF_ERR)
    #define GEODE_UNWRAP_INTO_IF_ERR(variable, ...)       \
        auto GEODE_CONCAT(res, __LINE__) = (__VA_ARGS__); \
        GEODE_CONCAT(res, __LINE__).isErr() &&            \
            (variable = std::move(GEODE_CONCAT(res, __LINE__)).asErr().unwrapVoidSafe(), true)
#endif

#if !defined(GEODE_UNWRAP_IF_SOME)
    #define GEODE_UNWRAP_IF_SOME(variable, ...)                                                    \
        auto [variable, GEODE_CONCAT(res, __LINE__)] = std::make_pair(                             \
            geode::impl::OptionalType<std::remove_cvref_t<decltype(__VA_ARGS__)>>{}, (__VA_ARGS__) \
        );                                                                                         \
        GEODE_CONCAT(res, __LINE__).has_value() &&                                                 \
            (variable = std::move(GEODE_CONCAT(res, __LINE__)).value(), true)
#endif

#if !defined(GEODE_UNWRAP_INTO_IF_SOME)
    #define GEODE_UNWRAP_INTO_IF_SOME(variable, ...)      \
        auto GEODE_CONCAT(res, __LINE__) = (__VA_ARGS__); \
        GEODE_CONCAT(res, __LINE__).has_value() &&        \
            (variable = std::move(GEODE_CONCAT(res, __LINE__)).value(), true)
#endif

#if !defined(GEODE_UNWRAP_OR_ELSE)
    #define GEODE_UNWRAP_OR_ELSE(okVariable, errVariable, ...)                                           \
        geode::impl::ResultOkTypeVoidSafe<std::remove_cvref_t<decltype(__VA_ARGS__)>> okVariable;        \
        auto GEODE_CONCAT(res, __LINE__) = __VA_ARGS__;                                                  \
        if (geode::impl::ResultErrTypeVoidSafe<std::remove_cvref_t<decltype(__VA_ARGS__)>> errVariable;  \
            GEODE_CONCAT(res, __LINE__).isErr() &&                                                       \
                (errVariable = std::move(GEODE_CONCAT(res, __LINE__)).asErr().unwrapVoidSafe(), true) || \
            (okVariable = std::move(GEODE_CONCAT(res, __LINE__)).asOk().unwrapVoidSafe(), false))
#endif

#if !defined(GEODE_UNWRAP_INTO_OR_ELSE)
    #define GEODE_UNWRAP_INTO_OR_ELSE(okVariable, errVariable, ...)                                      \
        auto GEODE_CONCAT(res, __LINE__) = __VA_ARGS__;                                                  \
        if (geode::impl::ResultErrTypeVoidSafe<std::remove_cvref_t<decltype(__VA_ARGS__)>> errVariable;  \
            GEODE_CONCAT(res, __LINE__).isErr() &&                                                       \
                (errVariable = std::move(GEODE_CONCAT(res, __LINE__)).asErr().unwrapVoidSafe(), true) || \
            (okVariable = std::move(GEODE_CONCAT(res, __LINE__)).asOk().unwrapVoidSafe(), false))
#endif

#if !defined(GEODE_UNWRAP_EITHER)
    #define GEODE_UNWRAP_EITHER(okVariable, errVariable, ...)                                          \
        auto [okVariable, errVariable, GEODE_CONCAT(res, __LINE__)] = std::make_tuple(                 \
            geode::impl::ResultOkTypeVoidSafe<std::remove_cvref_t<decltype(__VA_ARGS__)>>{},           \
            geode::impl::ResultErrTypeVoidSafe<std::remove_cvref_t<decltype(__VA_ARGS__)>>{},           \
            (__VA_ARGS__)                                                                              \
        );                                                                                             \
        GEODE_CONCAT(res, __LINE__).isOk() &&                                                          \
                (okVariable = std::move(GEODE_CONCAT(res, __LINE__)).asOk().unwrapVoidSafe(), true) || \
            (errVariable = std::move(GEODE_CONCAT(res, __LINE__)).asErr().unwrapVoidSafe(), false)
#endif

#if !defined(GEODE_UNWRAP_INTO_EITHER)
    #define GEODE_UNWRAP_INTO_EITHER(okVariable, errVariable, ...)                                     \
        auto GEODE_CONCAT(res, __LINE__) = (__VA_ARGS__);                                              \
        GEODE_CONCAT(res, __LINE__).isOk() &&                                                          \
                (okVariable = std::move(GEODE_CONCAT(res, __LINE__)).asOk().unwrapVoidSafe(), true) || \
            (errVariable = std::move(GEODE_CONCAT(res, __LINE__)).asErr().unwrapVoidSafe(), false)
#endif

// Internal macros

#if !defined(GEODE_RESULT_IMPL_THROW)
    #if __cpp_exceptions
        #define GEODE_RESULT_IMPL_THROW(expr) throw expr
    #else
        // used when `-fno-exceptions` is active
        #define GEODE_RESULT_IMPL_THROW(expr) std::terminate()
    #endif
#endif

#if !defined(GEODE_RESULT_ASSUME)
    #if defined(__clang__)
        #define GEODE_RESULT_ASSUME(expr) __builtin_assume(expr)
    #elif defined(__GNUC__)
        #define GEODE_RESULT_ASSUME(expr) ((expr) ? (void)0 : __builtin_unreachable())
    #elif defined(_MSC_VER)
        #define GEODE_RESULT_ASSUME(expr) __assume(expr)
    #else
        #define GEODE_RESULT_ASSUME(expr) ((void)0)
    #endif
#endif

namespace geode {
    template <class OkType, class ErrType>
    class Result;

    namespace impl {
        template <class OkType>
        class OkContainer;

        template <class ErrType>
        class ErrContainer;

        template <class OkType, class ErrType>
        class ResultData;

        template <class OkType, class ErrType>
        class ResultDataWrapper;
    }

    template <class OkType>
    constexpr inline impl::OkContainer<OkType> Ok(OkType&& ok);

    template <class ErrType>
    constexpr inline impl::ErrContainer<ErrType> Err(ErrType&& err);

    template <class OkType>
    constexpr inline impl::OkContainer<OkType&> Ok(OkType& ok);

    template <class ErrType>
    constexpr inline impl::ErrContainer<ErrType&> Err(ErrType& err);

    constexpr inline impl::OkContainer<void> Ok();

    constexpr inline impl::ErrContainer<void> Err();

    namespace impl {
        template <class OkType>
        class OkContainer final {
        protected:
            OkType m_ok;

            constexpr explicit OkContainer(OkType&& ok
            ) noexcept(std::is_nothrow_move_constructible_v<OkType>) : m_ok(std::move(ok)) {}

            constexpr explicit OkContainer(OkType const& ok
            ) noexcept(std::is_nothrow_copy_constructible_v<OkType>) : m_ok(ok) {}

        public:
            constexpr OkType&& unwrap() && noexcept {
                return std::move(m_ok);
            }

            constexpr OkType const& unwrap() const& noexcept {
                return m_ok;
            }

            constexpr OkType& unwrap() & noexcept {
                return m_ok;
            }

            constexpr OkType&& unwrapVoidSafe() && noexcept {
                return std::move(m_ok);
            }

            constexpr OkType const& unwrapVoidSafe() const& noexcept {
                return m_ok;
            }

            constexpr OkType& unwrapVoidSafe() & noexcept {
                return m_ok;
            }

            friend constexpr impl::OkContainer<OkType> geode::Ok<OkType>(OkType&& ok);

            template <class OkType2, class ErrType2>
            friend class geode::Result;
        };

        template <class OkType>
        class OkContainer<OkType&> final {
        protected:
            OkType& m_ok;

            constexpr explicit OkContainer(OkType& ok) noexcept : m_ok(ok) {}

        public:
            constexpr OkType& unwrap() && noexcept {
                return m_ok;
            }

            constexpr OkType const& unwrap() const& noexcept {
                return m_ok;
            }

            constexpr OkType& unwrapVoidSafe() && noexcept {
                return m_ok;
            }

            constexpr OkType const& unwrapVoidSafe() const& noexcept {
                return m_ok;
            }

            friend constexpr impl::OkContainer<OkType&> geode::Ok<OkType>(OkType& ok);

            template <class OkType2, class ErrType2>
            friend class geode::Result;
        };

        template <>
        class OkContainer<void> final {
        protected:
            std::monostate m_ok;

            constexpr explicit OkContainer() {}

        public:
            constexpr std::monostate unwrapVoidSafe() && noexcept {
                return m_ok;
            }

            friend constexpr impl::OkContainer<void> geode::Ok();

            template <class OkType2, class ErrType2>
            friend class geode::Result;
        };

        template <class ErrType>
        class ErrContainer final {
        protected:
            ErrType m_err;

            constexpr explicit ErrContainer(ErrType&& err
            ) noexcept(std::is_nothrow_move_constructible_v<ErrType>) : m_err(std::move(err)) {}

            constexpr explicit ErrContainer(ErrType const& err
            ) noexcept(std::is_nothrow_copy_constructible_v<ErrType>) : m_err(err) {}

        public:
            constexpr ErrType&& unwrap() && noexcept {
                return std::move(m_err);
            }

            constexpr ErrType const& unwrap() const& noexcept {
                return m_err;
            }

            constexpr ErrType& unwrap() & noexcept {
                return m_err;
            }

            constexpr ErrType&& unwrapVoidSafe() && noexcept {
                return std::move(m_err);
            }

            constexpr ErrType const& unwrapVoidSafe() const& noexcept {
                return m_err;
            }

            constexpr ErrType& unwrapVoidSafe() & noexcept {
                return m_err;
            }

            friend constexpr impl::ErrContainer<ErrType> geode::Err<ErrType>(ErrType&& err);

            template <class OkType2, class ErrType2>
            friend class geode::Result;
        };

        template <class ErrType>
        class ErrContainer<ErrType&> final {
        protected:
            ErrType& m_err;

            constexpr explicit ErrContainer(ErrType& err) noexcept : m_err(err) {}

        public:
            constexpr ErrType& unwrap() && noexcept {
                return m_err;
            }

            constexpr ErrType const& unwrap() const& noexcept {
                return m_err;
            }

            constexpr ErrType& unwrapVoidSafe() && noexcept {
                return m_err;
            }

            constexpr ErrType const& unwrapVoidSafe() const& noexcept {
                return m_err;
            }

            friend constexpr impl::ErrContainer<ErrType&> geode::Err<ErrType>(ErrType& err);

            template <class OkType2, class ErrType2>
            friend class geode::Result;
        };

        template <>
        class ErrContainer<void> final {
        protected:
            std::monostate m_err;

            constexpr explicit ErrContainer() {}

        public:
            constexpr std::monostate unwrapVoidSafe() const& noexcept {
                return m_err;
            }

            friend constexpr impl::ErrContainer<void> geode::Err();

            template <class OkType2, class ErrType2>
            friend class geode::Result;
        };

        template <class Type>
        struct IsOptionalImpl : std::false_type {
            using type = void;
        };

        template <class Type>
        struct IsOptionalImpl<std::optional<Type>> : std::true_type {
            using type = Type;
        };

        template <class Type>
        concept IsOptional = IsOptionalImpl<Type>::value;

        template <class Type>
        using OptionalType = typename IsOptionalImpl<Type>::type;

        template <class Type>
        struct IsResultImpl : std::false_type {
            using OkType = void;
            using ErrType = void;
        };

        template <class OkType2, class ErrType2>
        struct IsResultImpl<Result<OkType2, ErrType2>> : std::true_type {
            using OkType = OkType2;
            using ErrType = ErrType2;
        };

        template <class Type>
        using ResultOkType = typename IsResultImpl<Type>::OkType;

        template <class Type>
        using ResultErrType = typename IsResultImpl<Type>::ErrType;

        template <class Type>
        struct IsResultImplVoidSafe : std::false_type {
            using OkType = void;
            using ErrType = void;
        };

        template <>
        struct IsResultImplVoidSafe<Result<void, void>> : std::true_type {
            using OkType = std::monostate;
            using ErrType = std::monostate;
        };

        template <class OkType2>
        struct IsResultImplVoidSafe<Result<OkType2, void>> : std::true_type {
            using OkType = OkType2;
            using ErrType = std::monostate;
        };

        template <class ErrType2>
        struct IsResultImplVoidSafe<Result<void, ErrType2>> : std::true_type {
            using OkType = std::monostate;
            using ErrType = ErrType2;
        };

        template <class OkType2, class ErrType2>
        struct IsResultImplVoidSafe<Result<OkType2, ErrType2>> : std::true_type {
            using OkType = OkType2;
            using ErrType = ErrType2;
        };

        template <class Type>
        using ResultOkTypeVoidSafe = typename IsResultImplVoidSafe<Type>::OkType;

        template <class Type>
        using ResultErrTypeVoidSafe = typename IsResultImplVoidSafe<Type>::ErrType;

        struct OkTag {};

        struct ErrTag {};

        template <class Type>
        concept IsStringStreamable = requires(std::stringstream ss, Type t) { ss << t; };
    }

    template <class Type>
    concept IsResult = impl::IsResultImpl<Type>::value;

    /// @brief Constructs a new Ok value
    /// @param ok the value to wrap in an Ok
    /// @return a new Ok value
    template <class OkType>
    constexpr impl::OkContainer<OkType> Ok(OkType&& ok) {
        return impl::OkContainer<OkType>(std::forward<OkType>(ok));
    }

    /// @brief Constructs a new Err value
    /// @param err the value to wrap in an Err
    /// @return a new Err value
    template <class ErrType>
    constexpr impl::ErrContainer<ErrType> Err(ErrType&& err) {
        return impl::ErrContainer<ErrType>(std::forward<ErrType>(err));
    }

    /// @brief Constructs a new Ok value
    /// @param ok the reference to wrap in an Ok
    /// @return a new Ok value
    template <class OkType>
    constexpr impl::OkContainer<OkType&> Ok(OkType& ok) {
        return impl::OkContainer<OkType&>(ok);
    }

    /// @brief Constructs a new Err value
    /// @param err the reference to wrap in an Err
    /// @return a new Err value
    template <class ErrType>
    constexpr impl::ErrContainer<ErrType&> Err(ErrType& err) {
        return impl::ErrContainer<ErrType&>(err);
    }

    /// @brief Constructs a new void Ok value
    /// @return a new void Ok value
    constexpr impl::OkContainer<void> Ok() {
        return impl::OkContainer<void>();
    }

    /// @brief Constructs a new void Err value
    /// @return a new void Err value
    constexpr impl::ErrContainer<void> Err() {
        return impl::ErrContainer<void>();
    }

    class UnwrapException : public std::runtime_error {
    public:
        template <class T>
            requires(impl::IsStringStreamable<T>)
        UnwrapException(impl::ErrTag, T&& err) :
            std::runtime_error(
                (std::stringstream{} << "Called unwrap on an Err Result: " << std::forward<T>(err)).str()
            ) {}

        template <class T>
            requires(!impl::IsStringStreamable<T>)
        UnwrapException(impl::ErrTag, T&& err) :
            std::runtime_error("Called unwrap on an Err Result") {}

        template <class T>
            requires(impl::IsStringStreamable<T>)
        UnwrapException(impl::OkTag, T&& ok) :
            std::runtime_error(
                (std::stringstream{} << "Called unwrapErr on an Ok Result: " << std::forward<T>(ok)).str()
            ) {}

        template <class T>
            requires(!impl::IsStringStreamable<T>)
        UnwrapException(impl::OkTag, T&& ok) :
            std::runtime_error("Called unwrapErr on an Ok Result") {}

        UnwrapException(UnwrapException const&) = default;
        UnwrapException(UnwrapException&&) = default;
        ~UnwrapException() = default;

        template <class OkType, class ErrType>
        friend class ResultData;
    };

    namespace impl {
        template <class Type>
        using ProtectedType = std::conditional_t<
            std::is_reference_v<Type>,
            std::reference_wrapper<std::remove_reference_t<Type>>, Type>;

        template <class Type>
        using NothrowTraitType = std::conditional_t<std::is_void_v<Type>, std::monostate, ProtectedType<Type>>;

        template <class SrcOk, class SrcErr, class DstOk, class DstErr>
        inline constexpr bool NothrowMoveConvertible =
            std::is_nothrow_constructible_v<NothrowTraitType<DstOk>, NothrowTraitType<SrcOk>&&>
            && std::is_nothrow_constructible_v<NothrowTraitType<DstErr>, NothrowTraitType<SrcErr>&&>;

        template <class SrcOk, class SrcErr, class DstOk, class DstErr>
        inline constexpr bool NothrowCopyConvertible =
            std::is_nothrow_constructible_v<NothrowTraitType<DstOk>, NothrowTraitType<SrcOk> const&>
            && std::is_nothrow_constructible_v<NothrowTraitType<DstErr>, NothrowTraitType<SrcErr> const&>;

        template <class SrcOk, class SrcErr, class DstOk, class DstErr>
        struct VariantCast {
            static auto cast(const std::variant<SrcOk, SrcErr>& src) {
                if (auto first = std::get_if<0>(&src)) {
                    return std::variant<DstOk, DstErr>(std::in_place_index<0>, static_cast<DstOk>(*first));
                }
                auto second = std::get_if<1>(&src);
                return std::variant<DstOk, DstErr>(std::in_place_index<1>, static_cast<DstErr>(*second));
            }

            static auto cast(std::variant<SrcOk, SrcErr>&& src) {
                if (auto first = std::get_if<0>(&src)) {
                    return std::variant<DstOk, DstErr>(std::in_place_index<0>, static_cast<DstOk>(std::move(*first)));
                }
                auto second = std::get_if<1>(&src);
                return std::variant<DstOk, DstErr>(std::in_place_index<1>, static_cast<DstErr>(std::move(*second)));
            }
        };

        template <class SrcErr, class DstErr>
        struct VariantCast<void, SrcErr, void, DstErr> {
            static auto cast(const std::variant<std::monostate, SrcErr>& src) {
                if (std::holds_alternative<std::monostate>(src)) {
                    return std::variant<std::monostate, DstErr>(std::in_place_index<0>);
                }
                auto second = std::get_if<1>(&src);
                return std::variant<std::monostate, DstErr>(std::in_place_index<1>, static_cast<DstErr>(*second));
            }

            static auto cast(std::variant<std::monostate, SrcErr>&& src) {
                if (std::holds_alternative<std::monostate>(src)) {
                    return std::variant<std::monostate, DstErr>(std::in_place_index<0>);
                }
                auto second = std::get_if<1>(&src);
                return std::variant<std::monostate, DstErr>(std::in_place_index<1>, static_cast<DstErr>(std::move(*second)));
            }
        };

        template <class SrcOk, class DstOk>
        struct VariantCast<SrcOk, void, DstOk, void> {
            static auto cast(const std::variant<SrcOk, std::monostate>& src) {
                if (std::holds_alternative<std::monostate>(src)) {
                    return std::variant<DstOk, std::monostate>(std::in_place_index<1>);
                }
                auto first = std::get_if<0>(&src);
                return std::variant<DstOk, std::monostate>(std::in_place_index<0>, static_cast<DstOk>(*first));
            }

            static auto cast(std::variant<SrcOk, std::monostate>&& src) {
                if (std::holds_alternative<std::monostate>(src)) {
                    return std::variant<DstOk, std::monostate>(std::in_place_index<1>);
                }
                auto first = std::get_if<0>(&src);
                return std::variant<DstOk, std::monostate>(std::in_place_index<0>, static_cast<DstOk>(std::move(*first)));
            }
        };

        // transparent conversion for identical types
        template <class OkType, class ErrType>
        struct VariantCast<OkType, ErrType, OkType, ErrType> {
            static auto cast(const std::variant<OkType, ErrType>& src) {
                return src;
            }

            static auto cast(std::variant<OkType, ErrType>&& src) {
                return std::move(src);
            }
        };

        template <class OkType, class ErrType>
        class ResultData {
        protected:
            template <typename OkType2, typename ErrType2>
            friend class ResultData;

            using ProtectedOkType = std::conditional_t<
                std::is_reference_v<OkType>,
                std::reference_wrapper<std::remove_reference_t<OkType>>, OkType>;
            using ProtectedErrType = std::conditional_t<
                std::is_reference_v<ErrType>,
                std::reference_wrapper<std::remove_reference_t<ErrType>>, ErrType>;

            std::variant<ProtectedOkType, ProtectedErrType> m_data;

            template <std::size_t Index, class ClassType>
                requires(Index == 0 ? std::constructible_from<ProtectedOkType, ClassType> : std::constructible_from<ProtectedErrType, ClassType>)
            constexpr ResultData(
                std::in_place_index_t<Index> index, ClassType&& ok
            ) noexcept(Index == 0 ? std::is_nothrow_constructible_v<ProtectedOkType, ClassType> : std::is_nothrow_constructible_v<ProtectedErrType, ClassType>) :
                m_data(index, std::forward<ClassType>(ok)) {}

            template <class OkType2, class ErrType2>
            constexpr ResultData(ResultData<OkType2, ErrType2>&& other
            ) noexcept(NothrowMoveConvertible<OkType2, ErrType2, OkType, ErrType>) :
                m_data(VariantCast<ProtectedType<OkType2>, ProtectedType<ErrType2>, ProtectedOkType, ProtectedErrType>::cast(std::move(other.m_data))) {}

            template <class OkType2, class ErrType2>
            constexpr ResultData(ResultData<OkType2, ErrType2> const& other
            ) noexcept(NothrowCopyConvertible<OkType2, ErrType2, OkType, ErrType>) :
                m_data(VariantCast<ProtectedType<OkType2>, ProtectedType<ErrType2>, ProtectedOkType, ProtectedErrType>::cast(other.m_data)) {}
        public:
            constexpr OkContainer<OkType> asOk() && noexcept
                requires(!std::is_reference_v<OkType>)
            {
                return Ok(std::move(*std::get_if<0>(&m_data)));
            }

            constexpr OkContainer<OkType> asOk() const& noexcept
                requires(!std::is_reference_v<OkType>)
            {
                return Ok(static_cast<OkType>(*std::get_if<0>(&m_data)));
            }

            constexpr OkContainer<OkType&> asOk() && noexcept
                requires(std::is_reference_v<OkType>)
            {
                return Ok(std::get_if<0>(&m_data)->get());
            }

            constexpr OkContainer<OkType&> asOk() const& noexcept
                requires(std::is_reference_v<OkType>)
            {
                return Ok(std::get_if<0>(&m_data)->get());
            }

            constexpr ErrContainer<ErrType> asErr() && noexcept
                requires(!std::is_reference_v<ErrType>)
            {
                return Err(std::move(*std::get_if<1>(&m_data)));
            }

            constexpr ErrContainer<ErrType> asErr() const& noexcept
                requires(!std::is_reference_v<ErrType>)
            {
                return Err(static_cast<ErrType>(*std::get_if<1>(&m_data)));
            }

            constexpr ErrContainer<ErrType&> asErr() && noexcept
                requires(std::is_reference_v<ErrType>)
            {
                return Err(std::get_if<1>(&m_data)->get());
            }

            constexpr ErrContainer<ErrType&> asErr() const& noexcept
                requires(std::is_reference_v<ErrType>)
            {
                return Err(std::get_if<1>(&m_data)->get());
            }

            /// @brief Returns true if the Result is Ok
            /// @return true if the Result is Ok
            constexpr bool isOk() const noexcept {
                auto idx = m_data.index();
                GEODE_RESULT_ASSUME(idx <= 1);
                return idx == 0;
            }

            /// @brief Returns true if the Result is Err
            /// @return true if the Result is Err
            constexpr bool isErr() const noexcept {
                return !isOk();
            }

            /// @brief Unwraps the Ok value from the Result
            /// @throw UnwrapException if the Result is Err
            /// @return the Ok value
            constexpr OkType&& unwrap() && {
                if (auto* ptr = std::get_if<0>(&m_data)) {
                    return std::move(*ptr);
                }
                else {
                    GEODE_RESULT_IMPL_THROW(UnwrapException(ErrTag{}, *std::get_if<1>(&m_data)));
                }
            }

            /// @brief Unwraps the Ok value from the Result
            /// @throw UnwrapException if the Result is Err
            /// @return the Ok value
            constexpr OkType& unwrap() & {
                if (auto* ptr = std::get_if<0>(&m_data)) {
                    return *ptr;
                }
                else {
                    GEODE_RESULT_IMPL_THROW(UnwrapException(ErrTag{}, *std::get_if<1>(&m_data)));
                }
            }

            /// @brief Unwraps the Ok value from the Result
            /// @throw UnwrapException if the Result is Err
            /// @return the Ok value
            constexpr OkType const& unwrap() const& {
                if (auto* ptr = std::get_if<0>(&m_data)) {
                    return *ptr;
                }
                else {
                    GEODE_RESULT_IMPL_THROW(UnwrapException(ErrTag{}, *std::get_if<1>(&m_data)));
                }
            }

            /// @brief Unwraps the Err value from the Result
            /// @throw UnwrapException if the Result is Ok
            /// @return the Err value
            constexpr ErrType&& unwrapErr() && {
                if (auto* ptr = std::get_if<1>(&m_data)) {
                    return std::move(*ptr);
                }
                else {
                    GEODE_RESULT_IMPL_THROW(UnwrapException(OkTag{}, *std::get_if<0>(&m_data)));
                }
            }

            /// @brief Unwraps the Err value from the Result
            /// @throw UnwrapException if the Result is Ok
            /// @return the Err value
            constexpr ErrType& unwrapErr() & {
                if (auto* ptr = std::get_if<1>(&m_data)) {
                    return *ptr;
                }
                else {
                    GEODE_RESULT_IMPL_THROW(UnwrapException(OkTag{}, *std::get_if<0>(&m_data)));
                }
            }

            /// @brief Unwraps the Err value from the Result
            /// @throw UnwrapException if the Result is Ok
            /// @return the Err value
            constexpr ErrType const& unwrapErr() const& {
                if (auto* ptr = std::get_if<1>(&m_data)) {
                    return *ptr;
                }
                else {
                    GEODE_RESULT_IMPL_THROW(UnwrapException(OkTag{}, *std::get_if<0>(&m_data)));
                }
            }

            /// @brief Returns a Result with references to the underlying values
            /// @return a Result with references to the underlying values
            constexpr Result<OkType&, ErrType&> asRef() noexcept;

            /// @brief Returns a Result with const references to the underlying values
            /// @return a Result with const references to the underlying values
            constexpr Result<OkType const&, ErrType const&> asConst() const noexcept;

            /// @brief Unwraps the Ok value from the Result, default constructing if unavailable
            /// @return the Ok value if available, otherwise a default constructed Ok value
            constexpr OkType unwrapOrDefault(
            ) && noexcept(std::is_nothrow_default_constructible_v<OkType> && std::is_nothrow_move_constructible_v<OkType>)
                requires std::default_initializable<OkType>
            {
                if (auto* ptr = std::get_if<0>(&m_data)) {
                    return std::move(*ptr);
                }
                else {
                    return OkType();
                }
            }

            /// @brief Unwraps the Ok value from the Result, default constructing if unavailable
            /// @return the Ok value if available, otherwise a default constructed Ok value
            constexpr OkType unwrapOrDefault(
            ) const& noexcept(std::is_nothrow_default_constructible_v<OkType> && std::is_nothrow_move_constructible_v<OkType>)
                requires std::default_initializable<OkType>
            {
                if (auto* ptr = std::get_if<0>(&m_data)) {
                    return *ptr;
                }
                else {
                    return OkType();
                }
            }

            /// @brief Unwraps the Ok value from the Result, returning a default value if unavailable
            /// @param defaultValue the default value to return if the Result is Err
            /// @return the Ok value if available, otherwise the default value
            constexpr OkType unwrapOr(auto&& defaultValue
            ) && noexcept(std::is_nothrow_move_constructible_v<OkType>)
                requires std::constructible_from<OkType, decltype(defaultValue)>
            {
                if (auto* ptr = std::get_if<0>(&m_data)) {
                    return std::move(*ptr);
                }
                else {
                    return defaultValue;
                }
            }

            /// @brief Unwraps the Ok value from the Result, returning a default value if unavailable
            /// @param defaultValue the default value to return if the Result is Err
            /// @return the Ok value if available, otherwise the default value
            constexpr OkType unwrapOr(auto&& defaultValue
            ) const& noexcept(std::is_nothrow_move_constructible_v<OkType>)
                requires std::constructible_from<OkType, decltype(defaultValue)>
            {
                if (auto* ptr = std::get_if<0>(&m_data)) {
                    return *ptr;
                }
                else {
                    return defaultValue;
                }
            }

            /// @brief Unwraps the Ok value from the Result, returning the result of an
            /// operation if unavailable
            /// @param operation the operation to perform if the Result is Err
            /// @return the Ok value if available, otherwise the result of the operation
            constexpr OkType unwrapOrElse(std::invocable auto&& operation
            ) && noexcept(std::is_nothrow_invocable_v<decltype(operation)>)
                requires std::constructible_from<OkType, std::invoke_result_t<decltype(operation)>>
            {
                if (auto* ptr = std::get_if<0>(&m_data)) {
                    return std::move(*ptr);
                }
                else {
                    return operation();
                }
            }

            /// @brief Unwraps the Ok value from the Result, returning the result of an
            /// operation if unavailable
            /// @param operation the operation to perform if the Result is Err
            /// @return the Ok value if available, otherwise the result of the operation
            constexpr OkType unwrapOrElse(std::invocable auto&& operation
            ) const& noexcept(std::is_nothrow_invocable_v<decltype(operation)>)
                requires std::constructible_from<OkType, std::invoke_result_t<decltype(operation)>>
            {
                if (auto* ptr = std::get_if<0>(&m_data)) {
                    return *ptr;
                }
                else {
                    return operation();
                }
            }

            /// @brief Returns a Result with a copied Ok value
            /// @return a Result with a copied Ok value
            constexpr Result<std::remove_reference_t<OkType>, ErrType> copied() const
                noexcept(std::is_nothrow_copy_constructible_v<OkType>)
                requires(std::is_reference_v<OkType>);

        protected:
            constexpr void inspectInternal(std::invocable<OkType const&> auto&& operation) const
                noexcept(noexcept(operation(std::declval<OkType const&>()))) {
                if (auto* ptr = std::get_if<0>(&m_data)) {
                    operation(*ptr);
                }
            }

            constexpr void inspectInternalErr(std::invocable<ErrType const&> auto&& operation) const
                noexcept(noexcept(operation(std::declval<ErrType const&>()))) {
                if (auto* ptr = std::get_if<1>(&m_data)) {
                    operation(*ptr);
                }
            }
        };

        template <class ErrType>
        class ResultData<void, ErrType> {
        protected:
            template <typename OkType2, typename ErrType2>
            friend class ResultData;

            using ProtectedErrType = std::conditional_t<
                std::is_reference_v<ErrType>,
                std::reference_wrapper<std::remove_reference_t<ErrType>>, ErrType>;
            std::variant<std::monostate, ProtectedErrType> m_data;

            template <std::size_t Index, class ClassType>
                requires std::constructible_from<ErrType, ClassType>
            constexpr ResultData(
                std::in_place_index_t<Index> index, ClassType&& err
            ) noexcept(std::is_nothrow_constructible_v<ProtectedErrType, ClassType>) :
                m_data(index, std::forward<ClassType>(err)) {}

            template <std::size_t Index>
            constexpr ResultData(std::in_place_index_t<Index> index) noexcept : m_data(index) {}

            template <class ErrType2>
            constexpr ResultData(ResultData<void, ErrType2>&& other
            ) noexcept(NothrowMoveConvertible<void, ErrType2, void, ErrType>) :
                m_data(VariantCast<void, ProtectedType<ErrType2>, void, ProtectedErrType>::cast(std::move(other.m_data))) {}

            template <class ErrType2>
            constexpr ResultData(ResultData<void, ErrType2> const& other
            ) noexcept(NothrowCopyConvertible<void, ErrType2, void, ErrType>) :
                m_data(VariantCast<void, ProtectedType<ErrType2>, void, ProtectedErrType>::cast(other.m_data)) {}

        public:
            constexpr OkContainer<void> asOk() const noexcept {
                return Ok();
            }

            constexpr ErrContainer<ErrType> asErr() && noexcept
                requires(!std::is_reference_v<ErrType>)
            {
                return Err(std::move(*std::get_if<1>(&m_data)));
            }

            constexpr ErrContainer<ErrType> asErr() const& noexcept
                requires(!std::is_reference_v<ErrType>)
            {
                return Err(static_cast<ErrType>(*std::get_if<1>(&m_data)));
            }

            constexpr ErrContainer<ErrType&> asErr() && noexcept
                requires(std::is_reference_v<ErrType>)
            {
                return Err(std::get_if<1>(&m_data)->get());
            }

            constexpr ErrContainer<ErrType&> asErr() const& noexcept
                requires(std::is_reference_v<ErrType>)
            {
                return Err(std::get_if<1>(&m_data)->get());
            }

            /// @brief Returns true if the Result is Ok
            /// @return true if the Result is Ok
            constexpr bool isOk() const noexcept {
                auto idx = m_data.index();
                GEODE_RESULT_ASSUME(idx <= 1);
                return idx == 0;
            }

            /// @brief Returns true if the Result is Err
            /// @return true if the Result is Err
            constexpr bool isErr() const noexcept {
                return !isOk();
            }

            /// @brief Unwraps the Result
            /// @throw UnwrapException if the Result is Err
            constexpr void unwrap() {
                if (isErr()) {
                    GEODE_RESULT_IMPL_THROW(UnwrapException(ErrTag{}, *std::get_if<1>(&m_data)));
                }
            }

            /// @brief Unwraps the Err value from the Result
            /// @throw UnwrapException if the Result is Ok
            /// @return the Err value
            constexpr ErrType&& unwrapErr() && {
                if (auto* ptr = std::get_if<1>(&m_data)) {
                    return std::move(*ptr);
                }
                else {
                    GEODE_RESULT_IMPL_THROW(UnwrapException(OkTag{}, *std::get_if<0>(&m_data)));
                }
            }

            /// @brief Unwraps the Err value from the Result
            /// @throw UnwrapException if the Result is Ok
            /// @return the Err value
            constexpr ErrType& unwrapErr() & {
                if (auto* ptr = std::get_if<1>(&m_data)) {
                    return *ptr;
                }
                else {
                    GEODE_RESULT_IMPL_THROW(UnwrapException(OkTag{}, *std::get_if<0>(&m_data)));
                }
            }

            /// @brief Unwraps the Err value from the Result
            /// @throw UnwrapException if the Result is Ok
            /// @return the Err value
            constexpr ErrType const& unwrapErr() const& {
                if (auto* ptr = std::get_if<1>(&m_data)) {
                    return *ptr;
                }
                else {
                    GEODE_RESULT_IMPL_THROW(UnwrapException(OkTag{}, *std::get_if<0>(&m_data)));
                }
            }

            /// @brief Returns a Result with references to the underlying values
            /// @return a Result with references to the underlying values
            constexpr Result<void, ErrType&> asRef() noexcept;

            /// @brief Returns a Result with const references to the underlying values
            /// @return a Result with const references to the underlying values
            constexpr Result<void, ErrType const&> asConst() const noexcept;

            /// @brief Returns a Result with a copied Ok value
            /// @return a Result with a copied Ok value
            constexpr Result<void, ErrType> copied() const noexcept;

        protected:
            constexpr void inspectInternalErr(std::invocable<ErrType const&> auto&& operation) const
                noexcept(noexcept(operation(std::declval<ErrType const&>()))) {
                if (auto* ptr = std::get_if<1>(&m_data)) {
                    operation(*ptr);
                }
            }
        };

        template <class OkType>
        class ResultData<OkType, void> {
        protected:
            template <typename OkType2, typename ErrType2>
            friend class ResultData;

            using ProtectedOkType = std::conditional_t<
                std::is_reference_v<OkType>,
                std::reference_wrapper<std::remove_reference_t<OkType>>, OkType>;
            std::variant<ProtectedOkType, std::monostate> m_data;

            template <std::size_t Index, class ClassType>
                requires std::constructible_from<OkType, ClassType>
            constexpr ResultData(
                std::in_place_index_t<Index> index, ClassType&& ok
            ) noexcept(std::is_nothrow_constructible_v<ProtectedOkType, ClassType>) :
                m_data(index, std::forward<ClassType>(ok)) {}

            template <std::size_t Index>
            constexpr ResultData(std::in_place_index_t<Index> index) noexcept : m_data(index) {}

            template <class OkType2>
            constexpr ResultData(ResultData<OkType2, void>&& other
            ) noexcept(NothrowMoveConvertible<OkType2, void, OkType, void>) :
                m_data(VariantCast<ProtectedType<OkType2>, void, ProtectedOkType, void>::cast(std::move(other.m_data))) {}

            template <class OkType2>
            constexpr ResultData(ResultData<OkType2, void> const& other
            ) noexcept(NothrowCopyConvertible<OkType2, void, OkType, void>) :
                m_data(VariantCast<ProtectedType<OkType2>, void, ProtectedOkType, void>::cast(other.m_data)) {}

        public:
            constexpr OkContainer<OkType> asOk() && noexcept
                requires(!std::is_reference_v<OkType>)
            {
                return Ok(std::move(*std::get_if<0>(&m_data)));
            }

            constexpr OkContainer<OkType> asOk() const& noexcept
                requires(!std::is_reference_v<OkType>)
            {
                return Ok(static_cast<OkType>(*std::get_if<0>(&m_data)));
            }

            constexpr OkContainer<OkType&> asOk() && noexcept
                requires(std::is_reference_v<OkType>)
            {
                return Ok(std::get_if<0>(&m_data)->get());
            }

            constexpr OkContainer<OkType&> asOk() const& noexcept
                requires(std::is_reference_v<OkType>)
            {
                return Ok(std::get_if<0>(&m_data)->get());
            }

            constexpr ErrContainer<void> asErr() const noexcept {
                return Err();
            }

            /// @brief Returns true if the Result is Ok
            /// @return true if the Result is Ok
            constexpr bool isOk() const noexcept {
                auto idx = m_data.index();
                GEODE_RESULT_ASSUME(idx <= 1);
                return idx == 0;
            }

            /// @brief Returns true if the Result is Err
            /// @return true if the Result is Err
            constexpr bool isErr() const noexcept {
                return !isOk();
            }

            /// @brief Unwraps the Ok value from the Result
            /// @throw UnwrapException if the Result is Err
            /// @return the Ok value
            constexpr OkType&& unwrap() && {
                if (auto* ptr = std::get_if<0>(&m_data)) {
                    return std::move(*ptr);
                }
                else {
                    GEODE_RESULT_IMPL_THROW(UnwrapException(ErrTag{}, *std::get_if<1>(&m_data)));
                }
            }

            /// @brief Unwraps the Ok value from the Result
            /// @throw UnwrapException if the Result is Err
            /// @return the Ok value
            constexpr OkType& unwrap() & {
                if (auto* ptr = std::get_if<0>(&m_data)) {
                    return *ptr;
                }
                else {
                    GEODE_RESULT_IMPL_THROW(UnwrapException(ErrTag{}, *std::get_if<1>(&m_data)));
                }
            }

            /// @brief Unwraps the Ok value from the Result
            /// @throw UnwrapException if the Result is Err
            /// @return the Ok value
            constexpr OkType const& unwrap() const& {
                if (auto* ptr = std::get_if<0>(&m_data)) {
                    return *ptr;
                }
                else {
                    GEODE_RESULT_IMPL_THROW(UnwrapException(ErrTag{}, *std::get_if<1>(&m_data)));
                }
            }

            /// @brief Unwraps the Err value from the Result
            /// @throw UnwrapException if the Result is Ok
            /// @return the Err value
            constexpr void unwrapErr() {
                if (isOk()) {
                    GEODE_RESULT_IMPL_THROW(UnwrapException(OkTag{}, *std::get_if<0>(&m_data)));
                }
            }

            /// @brief Returns a Result with references to the underlying values
            /// @return a Result with references to the underlying values
            constexpr Result<OkType&, void> asRef() noexcept;

            /// @brief Returns a Result with const references to the underlying values
            /// @return a Result with const references to the underlying values
            constexpr Result<OkType const&, void> asConst() const noexcept;

            /// @brief Unwraps the Ok value from the Result, default constructing if unavailable
            /// @return the Ok value if available, otherwise a default constructed Ok value
            constexpr OkType unwrapOrDefault(
            ) && noexcept(std::is_nothrow_default_constructible_v<OkType> && std::is_nothrow_move_constructible_v<OkType>)
                requires std::default_initializable<OkType>
            {
                if (auto* ptr = std::get_if<0>(&m_data)) {
                    return std::move(*ptr);
                }
                else {
                    return OkType();
                }
            }

            /// @brief Unwraps the Ok value from the Result, default constructing if unavailable
            /// @return the Ok value if available, otherwise a default constructed Ok value
            constexpr OkType unwrapOrDefault(
            ) const& noexcept(std::is_nothrow_default_constructible_v<OkType> && std::is_nothrow_move_constructible_v<OkType>)
                requires std::default_initializable<OkType>
            {
                if (auto* ptr = std::get_if<0>(&m_data)) {
                    return *ptr;
                }
                else {
                    return OkType();
                }
            }

            /// @brief Unwraps the Ok value from the Result, returning a default value if unavailable
            /// @param defaultValue the default value to return if the Result is Err
            /// @return the Ok value if available, otherwise the default value
            constexpr OkType unwrapOr(auto&& defaultValue
            ) && noexcept(std::is_nothrow_move_constructible_v<OkType>)
                requires std::constructible_from<OkType, decltype(defaultValue)>
            {
                if (auto* ptr = std::get_if<0>(&m_data)) {
                    return std::move(*ptr);
                }
                else {
                    return defaultValue;
                }
            }

            /// @brief Unwraps the Ok value from the Result, returning a default value if unavailable
            /// @param defaultValue the default value to return if the Result is Err
            /// @return the Ok value if available, otherwise the default value
            constexpr OkType unwrapOr(auto&& defaultValue
            ) const& noexcept(std::is_nothrow_move_constructible_v<OkType>)
                requires std::constructible_from<OkType, decltype(defaultValue)>
            {
                if (auto* ptr = std::get_if<0>(&m_data)) {
                    return *ptr;
                }
                else {
                    return defaultValue;
                }
            }

            /// @brief Unwraps the Ok value from the Result, returning the result of an
            /// operation if unavailable
            /// @param operation the operation to perform if the Result is Err
            /// @return the Ok value if available, otherwise the result of the operation
            constexpr OkType unwrapOrElse(std::invocable auto&& operation
            ) && noexcept(std::is_nothrow_invocable_v<decltype(operation)>)
                requires std::constructible_from<OkType, std::invoke_result_t<decltype(operation)>>
            {
                if (auto* ptr = std::get_if<0>(&m_data)) {
                    return std::move(*ptr);
                }
                else {
                    return operation();
                }
            }

            /// @brief Unwraps the Ok value from the Result, returning the result of an
            /// operation if unavailable
            /// @param operation the operation to perform if the Result is Err
            /// @return the Ok value if available, otherwise the result of the operation
            constexpr OkType unwrapOrElse(std::invocable auto&& operation
            ) const& noexcept(std::is_nothrow_invocable_v<decltype(operation)>)
                requires std::constructible_from<OkType, std::invoke_result_t<decltype(operation)>>
            {
                if (auto* ptr = std::get_if<0>(&m_data)) {
                    return *ptr;
                }
                else {
                    return operation();
                }
            }

            /// @brief Returns a Result with a copied Ok value
            /// @return a Result with a copied Ok value
            constexpr Result<std::remove_reference_t<OkType>, void> copied() const
                noexcept(std::is_nothrow_copy_constructible_v<OkType>)
                requires(std::is_reference_v<OkType>);

        protected:
            constexpr void inspectInternal(std::invocable<OkType const&> auto&& operation) const
                noexcept(noexcept(operation(std::declval<OkType const&>()))) {
                if (auto* ptr = std::get_if<0>(&m_data)) {
                    operation(*ptr);
                }
            }
        };

        template <>
        class ResultData<void, void> {
        protected:
            template <typename OkType2, typename ErrType2>
            friend class ResultData;

            std::variant<std::monostate, std::monostate> m_data;

            template <std::size_t Index>
            constexpr inline ResultData(std::in_place_index_t<Index> index) noexcept :
                m_data(index) {}

            constexpr inline ResultData(ResultData&&) noexcept {}

            constexpr inline ResultData(ResultData const&) noexcept {}

        public:
            constexpr inline OkContainer<void> asOk() const noexcept {
                return Ok();
            }

            constexpr inline ErrContainer<void> asErr() const noexcept {
                return Err();
            }

            /// @brief Returns true if the Result is Ok
            /// @return true if the Result is Ok
            constexpr inline bool isOk() const noexcept {
                auto idx = m_data.index();
                GEODE_RESULT_ASSUME(idx <= 1);
                return idx == 0;
            }

            /// @brief Returns true if the Result is Err
            /// @return true if the Result is Err
            constexpr inline bool isErr() const noexcept {
                return !isOk();
            }

            /// @brief Unwraps the Result
            /// @throw UnwrapException if the Result is Err
            constexpr void unwrap() {
                if (isErr()) {
                    GEODE_RESULT_IMPL_THROW(UnwrapException(ErrTag{}, *std::get_if<1>(&m_data)));
                }
            }

            /// @brief Unwraps the Err value from the Result
            /// @throw UnwrapException if the Result is Ok
            /// @return the Err value
            constexpr void unwrapErr() {
                if (isOk()) {
                    GEODE_RESULT_IMPL_THROW(UnwrapException(OkTag{}, *std::get_if<0>(&m_data)));
                }
            }

            /// @brief Returns a Result with references to the underlying values
            /// @return a Result with references to the underlying values
            constexpr inline Result<void, void> asRef() noexcept;

            /// @brief Returns a Result with const references to the underlying values
            /// @return a Result with const references to the underlying values
            constexpr inline Result<void, void> asConst() const noexcept;

            /// @brief Returns a Result with a copied Ok value
            /// @return a Result with a copied Ok value
            constexpr inline Result<void, void> copied() const noexcept;
        };

        template <class OkType, class ErrType>
        class ResultDataWrapper : public ResultData<OkType, ErrType> {
        public:
            template <class OkType2>
                requires std::constructible_from<OkType, OkType2>
            constexpr ResultDataWrapper(OkContainer<OkType2>&& ok
            ) noexcept(std::
                           is_nothrow_constructible_v<
                               ResultData<OkType, ErrType>, std::in_place_index_t<0>, OkType2>) :
                ResultData<OkType, ErrType>(std::in_place_index<0>, std::move(ok).unwrap()) {}

            template <class ErrType2>
                requires std::constructible_from<ErrType, ErrType2>
            constexpr ResultDataWrapper(ErrContainer<ErrType2>&& err
            ) noexcept(std::
                           is_nothrow_constructible_v<
                               ResultData<OkType, ErrType>, std::in_place_index_t<1>, ErrType2>) :
                ResultData<OkType, ErrType>(std::in_place_index<1>, std::move(err).unwrap()) {}


            template <class OkType2, class ErrType2>
            constexpr ResultDataWrapper(ResultDataWrapper<OkType2, ErrType2>&& other
            ) noexcept(NothrowMoveConvertible<OkType2, ErrType2, OkType, ErrType>) :
                ResultData<OkType, ErrType>(std::move(other)) {}

            template <class OkType2, class ErrType2>
            constexpr ResultDataWrapper(ResultDataWrapper<OkType2, ErrType2> const& other
            ) noexcept(NothrowCopyConvertible<OkType2, ErrType2, OkType, ErrType>) :
                ResultData<OkType, ErrType>(other) {}
        };

        template <class OkType>
        class ResultDataWrapper<OkType, void> : public ResultData<OkType, void> {
        public:
            template <class OkType2>
                requires std::constructible_from<OkType, OkType2>
            constexpr ResultDataWrapper(OkContainer<OkType2>&& ok
            ) noexcept(std::is_nothrow_constructible_v<ResultData<OkType, void>, std::in_place_index_t<0>, OkType2>) :
                ResultData<OkType, void>(std::in_place_index<0>, std::move(ok).unwrap()) {}

            constexpr ResultDataWrapper(ErrContainer<void>&&) noexcept(std::is_nothrow_constructible_v<
                                                                       ResultData<OkType, void>,
                                                                       std::in_place_index_t<1>>) :
                ResultData<OkType, void>(std::in_place_index<1>) {}

            template <class OkType2>
            constexpr ResultDataWrapper(ResultDataWrapper<OkType2, void>&& other
            ) noexcept(NothrowMoveConvertible<OkType2, void, OkType, void>) :
                ResultData<OkType, void>(std::move(other)) {}

            template <class OkType2>
            constexpr ResultDataWrapper(ResultDataWrapper<OkType2, void> const& other
            ) noexcept(NothrowCopyConvertible<OkType2, void, OkType, void>) :
                ResultData<OkType, void>(other) {}
        };

        template <class ErrType>
        class ResultDataWrapper<void, ErrType> : public ResultData<void, ErrType> {
        public:
            template <class ErrType2>
                requires std::constructible_from<ErrType, ErrType2>
            constexpr ResultDataWrapper(ErrContainer<ErrType2>&& err
            ) noexcept(std::
                           is_nothrow_constructible_v<
                               ResultData<void, ErrType>, std::in_place_index_t<1>, ErrType2>) :
                ResultData<void, ErrType>(std::in_place_index<1>, std::move(err).unwrap()) {}

            constexpr ResultDataWrapper(OkContainer<void>&&) noexcept(std::is_nothrow_constructible_v<
                                                                      ResultData<void, ErrType>,
                                                                      std::in_place_index_t<0>>) :
                ResultData<void, ErrType>(std::in_place_index<0>) {}

            template <class ErrType2>
            constexpr ResultDataWrapper(ResultDataWrapper<void, ErrType2>&& other
            ) noexcept(NothrowMoveConvertible<void, ErrType2, void, ErrType>) :
                ResultData<void, ErrType>(std::move(other)) {}

            template <class ErrType2>
            constexpr ResultDataWrapper(ResultDataWrapper<void, ErrType2> const& other
            ) noexcept(NothrowCopyConvertible<void, ErrType2, void, ErrType>) :
                ResultData<void, ErrType>(other) {}
        };

        template <>
        class ResultDataWrapper<void, void> : public ResultData<void, void> {
        public:
            constexpr inline ResultDataWrapper(OkContainer<void>&&) :
                ResultData<void, void>(std::in_place_index<0>) {}

            constexpr inline ResultDataWrapper(ErrContainer<void>&&) :
                ResultData<void, void>(std::in_place_index<1>) {}

            constexpr inline ResultDataWrapper(ResultDataWrapper&& other
            ) noexcept(std::is_nothrow_move_constructible_v<ResultData<void, void>>) :
                ResultData<void, void>(std::move(other)) {}

            constexpr inline ResultDataWrapper(ResultDataWrapper const& other
            ) noexcept(std::is_nothrow_copy_constructible_v<ResultData<void, void>>) :
                ResultData<void, void>(other) {}
        };
    }

    template <class OkType = void, class ErrType = std::string>
    class [[nodiscard]] Result final : public impl::ResultDataWrapper<OkType, ErrType> {
    public:
        using impl::ResultDataWrapper<OkType, ErrType>::ResultDataWrapper;

        Result() = delete;
        Result(Result const&) = default;
        Result(Result&&) = default;

        template <class OkType2, class ErrType2>
        Result(Result<OkType2, ErrType2> const& other
        ) noexcept(impl::NothrowCopyConvertible<OkType2, ErrType2, OkType, ErrType>) :
            impl::ResultDataWrapper<OkType, ErrType>(other) {}

        template <class OkType2, class ErrType2>
        constexpr Result(Result<OkType2, ErrType2>&& other
        ) noexcept(impl::NothrowMoveConvertible<OkType2, ErrType2, OkType, ErrType>) :
            impl::ResultDataWrapper<OkType, ErrType>(std::move(other)) {}

        constexpr Result& operator=(Result&& other
        ) noexcept(std::is_nothrow_move_assignable_v<impl::ResultData<OkType, ErrType>>) {
            if (this != &other) {
                this->m_data = std::move(other.m_data);
            }

            return *this;
        }

        /// @brief Returns true if the Result is Ok
        /// @return true if the Result is Ok
        constexpr explicit operator bool() const noexcept {
            return this->isOk();
        }

        /// @brief Returns true if the Result is equal to another Result
        /// @param other the Result to compare against
        /// @return true if the Results are equal
        template <class OkType2, class ErrType2>
        constexpr bool operator==(Result<OkType2, ErrType2> const& other) const noexcept {
            if (this->isOk() && other.isOk()) {
                return *std::get_if<0>(&this->m_data) == *std::get_if<0>(&other.m_data);
            }
            else if (this->isErr() && other.isErr()) {
                return *std::get_if<1>(&this->m_data) == *std::get_if<1>(&other.m_data);
            }
            return false;
        }

        /// @brief Returns true if the Result is equal to an Ok value
        /// @param other the Ok value to compare against
        /// @return true if the Result is Ok and the Ok value is equal
        template <class OkType2>
        constexpr bool operator==(impl::OkContainer<OkType2> const& other) const noexcept {
            if (auto* ptr = std::get_if<0>(&this->m_data)) {
                return *ptr == other.m_ok;
            }
            return false;
        }

        /// @brief Returns true if the Result is equal to an Err value
        /// @param other the Err value to compare against
        /// @return true if the Result is Err and the Err value is equal
        template <class ErrType2>
        constexpr bool operator==(impl::ErrContainer<ErrType2> const& other) const noexcept {
            if (auto* ptr = std::get_if<1>(&this->m_data)) {
                return *ptr == other.m_err;
            }
            return false;
        }

        /// @brief Returns true if the Result is not equal to another Result
        /// @param other the Result to compare against
        /// @return true if the Results are not equal
        template <class OkType2, class ErrType2>
        constexpr bool operator!=(Result<OkType2, ErrType2> const& other) const noexcept {
            return !(*this == other);
        }

        /// @brief Returns true if the Result is not equal to an Ok value
        /// @param other the Ok value to compare against
        /// @return true if the Result is not Ok or the Ok value is not equal
        template <class OkType2>
        constexpr bool operator!=(impl::OkContainer<OkType2> const& other) const noexcept {
            return !(*this == other);
        }

        /// @brief Returns true if the Result is not equal to an Err value
        /// @param other the Err value to compare against
        /// @return true if the Result is not Err or the Err value is not equal
        template <class ErrType2>
        constexpr bool operator!=(impl::ErrContainer<ErrType2> const& other) const noexcept {
            return !(*this == other);
        }

        /// @brief Unwraps the Ok value from the Result
        /// @throw UnwrapException if the Result is Err
        /// @return the Ok value
        /// @note Same behavior as Result::unwrap()
        constexpr decltype(auto) operator*() && noexcept
            requires(!std::same_as<OkType, void>)
        {
            return std::move(*this).unwrap();
        }

        /// @brief Unwraps the Ok value from the Result
        /// @throw UnwrapException if the Result is Err
        /// @return the Ok value
        /// @note Same behavior as Result::unwrap()
        constexpr decltype(auto) operator*() & noexcept
            requires(!std::same_as<OkType, void>)
        {
            return this->unwrap();
        }

        /// @brief Unwraps the Ok value from the Result
        /// @throw UnwrapException if the Result is Err
        /// @return the Ok value
        /// @note Same behavior as Result::unwrap()
        constexpr decltype(auto) operator*() const& noexcept
            requires(!std::same_as<OkType, void>)
        {
            return this->unwrap();
        }

        /// @brief Returns true if the Result is Ok and the Ok value satisfies the predicate
        /// @param predicate the predicate to check the Ok value against
        /// @return true if the Result is Ok and the Ok value satisfies the predicate
        constexpr bool isOkAnd(std::invocable<OkType> auto&& predicate
        ) && noexcept(noexcept(predicate(std::declval<OkType>()))) {
            return this->isOk() && predicate(std::move(*this).unwrap());
        }

        /// @brief Returns true if the Result is Ok and the Ok value satisfies the predicate
        /// @param predicate the predicate to check the Ok value against
        /// @return true if the Result is Ok and the Ok value satisfies the predicate
        constexpr bool isOkAnd(std::invocable<OkType> auto&& predicate
        ) const& noexcept(noexcept(predicate(std::declval<OkType>()))) {
            return this->isOk() && predicate(this->unwrap());
        }

        /// @brief Returns true if the Result is Err and the Err value satisfies the predicate
        /// @param predicate the predicate to check the Err value against
        /// @return true if the Result is Err and the Err value satisfies the predicate
        constexpr bool isErrAnd(std::invocable<ErrType> auto&& predicate
        ) && noexcept(noexcept(predicate(std::declval<ErrType>()))) {
            return this->isErr() && predicate(std::move(*this).unwrapErr());
        }

        /// @brief Returns true if the Result is Err and the Err value satisfies the predicate
        /// @param predicate the predicate to check the Err value against
        /// @return true if the Result is Err and the Err value satisfies the predicate
        constexpr bool isErrAnd(std::invocable<ErrType> auto&& predicate
        ) const& noexcept(noexcept(predicate(std::declval<ErrType>()))) {
            return this->isErr() && predicate(this->unwrapErr());
        }

        /// @brief Returns an std::optional containing the Ok value
        /// @return an std::optional containing the Ok value if the Result is Ok, otherwise std::nullopt
        constexpr std::optional<OkType> ok() && noexcept {
            if (this->isOk()) {
                return std::move(*this).unwrap();
            }
            else {
                return std::nullopt;
            }
        }

        /// @brief Returns an std::optional containing the Ok value
        /// @return an std::optional containing the Ok value if the Result is Ok, otherwise std::nullopt
        constexpr std::optional<OkType> ok() const& noexcept {
            if (this->isOk()) {
                return this->unwrap();
            }
            else {
                return std::nullopt;
            }
        }

        /// @brief Returns an std::optional containing the Err value
        /// @return an std::optional containing the Err value if the Result is Err, otherwise std::nullopt
        constexpr std::optional<ErrType> err() && noexcept {
            if (this->isErr()) {
                return std::move(*this).unwrapErr();
            }
            else {
                return std::nullopt;
            }
        }

        /// @brief Returns an std::optional containing the Err value
        /// @return an std::optional containing the Err value if the Result is Err, otherwise std::nullopt
        constexpr std::optional<ErrType> err() const& noexcept {
            if (this->isErr()) {
                return this->unwrapErr();
            }
            else {
                return std::nullopt;
            }
        }

        /// @brief Maps the Ok value to a new Ok value using an operation
        /// @param operation the operation to map the Ok value with
        /// @return a new Result with the mapped Ok value if the Result is Ok, otherwise the Err value
        template <class Operation>
            requires std::invocable<Operation, OkType>
        constexpr Result<std::invoke_result_t<Operation, OkType>, ErrType> map(Operation&& operation
        ) && noexcept(noexcept(operation(std::declval<OkType>()))) {
            if (this->isOk()) {
                return Ok(operation(std::move(*this).unwrap()));
            }
            else {
                return (*this).asErr();
            }
        }

        /// @brief Maps the Ok value to a new Ok value using an operation
        /// @param operation the operation to map the Ok value with
        /// @return a new Result with the mapped Ok value if the Result is Ok, otherwise the Err value
        template <class Operation>
            requires std::invocable<Operation, OkType>
        constexpr Result<std::invoke_result_t<Operation, OkType>, ErrType> map(Operation&& operation
        ) const& noexcept(noexcept(operation(std::declval<OkType>()))) {
            if (this->isOk()) {
                return Ok(operation(this->unwrap()));
            }
            else {
                return this->asErr();
            }
        }

        /// @brief Maps the Ok value to a new Ok value using an operation
        /// @param operation the operation to map the Ok value with
        /// @return a new Result with the mapped Ok value if the Result is Ok, otherwise the Err value
        template <class Operation>
            requires std::invocable<Operation>
        constexpr Result<std::invoke_result_t<Operation>, ErrType> map(Operation&& operation
        ) && noexcept(noexcept(operation())) {
            if (this->isOk()) {
                return Ok(operation());
            }
            else {
                return (*this).asErr();
            }
        }

        /// @brief Maps the Ok value to a new Ok value using an operation
        /// @param operation the operation to map the Ok value with
        /// @return a new Result with the mapped Ok value if the Result is Ok, otherwise the Err value
        template <class Operation>
            requires std::invocable<Operation>
        constexpr Result<std::invoke_result_t<Operation>, ErrType> map(Operation&& operation
        ) const& noexcept(noexcept(operation())) {
            if (this->isOk()) {
                return Ok(operation());
            }
            else {
                return this->asErr();
            }
        }

        /// @brief Maps the Ok value to a new value using an operation
        /// @param defaultValue the default value to return if the Result is Err
        /// @param operation the operation to map the Ok value with
        /// @return the mapped Ok value if the Result is Ok, otherwise the default value
        template <class OkType2, class Operation>
            requires(std::invocable<Operation, OkType> && std::convertible_to<std::invoke_result_t<Operation, OkType>, OkType2>)
        constexpr OkType2 mapOr(OkType2&& defaultValue, Operation&& operation) && noexcept(
            noexcept(operation(std::declval<OkType>()))
        ) {
            if (this->isOk()) {
                return operation(std::move(*this).unwrap());
            }
            else {
                return std::move(defaultValue);
            }
        }

        /// @brief Maps the Ok value to a new value using an operation
        /// @param defaultValue the default value to return if the Result is Err
        /// @param operation the operation to map the Ok value with
        /// @return the mapped Ok value if the Result is Ok, otherwise the default value
        template <class OkType2, class Operation>
            requires(std::invocable<Operation, OkType> && std::convertible_to<std::invoke_result_t<Operation, OkType>, OkType2>)
        constexpr OkType2 mapOr(OkType2&& defaultValue, Operation&& operation)
            const& noexcept(noexcept(operation(std::declval<OkType>()))) {
            if (this->isOk()) {
                return operation(this->unwrap());
            }
            else {
                return std::move(defaultValue);
            }
        }

        /// @brief Maps the Ok value to a new value using an operation
        /// @param defaultValue the default value to return if the Result is Err
        /// @param operation the operation to map the Ok value with
        /// @return the mapped Ok value if the Result is Ok, otherwise the default value
        template <class OkType2, class Operation>
            requires(std::invocable<Operation> && std::convertible_to<std::invoke_result_t<Operation>, OkType2>)
        constexpr OkType2 mapOr(OkType2&& defaultValue, Operation&& operation) noexcept(
            noexcept(operation())
        ) {
            if (this->isOk()) {
                return operation();
            }
            else {
                return std::move(defaultValue);
            }
        }

        /// @brief Maps the Ok value to a new value using an operation
        /// @param defaultValue the operation to perform if the Result is Err
        /// @param operation the operation to map the Ok value with
        /// @return the mapped Ok value if the Result is Ok, otherwise the result of the operation
        template <class DefaultValue, class Operation>
            requires(std::invocable<DefaultValue> && std::invocable<Operation, OkType> && std::convertible_to<std::invoke_result_t<DefaultValue>, std::invoke_result_t<Operation, OkType>>)
        constexpr std::invoke_result_t<Operation, OkType> mapOrElse(
            DefaultValue&& defaultValue, Operation&& operation
        ) && noexcept(noexcept(operation(std::declval<OkType>())) && noexcept(defaultValue())) {
            if (this->isOk()) {
                return operation(std::move(*this).unwrap());
            }
            else {
                return defaultValue();
            }
        }

        /// @brief Maps the Ok value to a new value using an operation
        /// @param defaultValue the operation to perform if the Result is Err
        /// @param operation the operation to map the Ok value with
        /// @return the mapped Ok value if the Result is Ok, otherwise the result of the operation
        template <class DefaultValue, class Operation>
            requires(std::invocable<DefaultValue> && std::invocable<Operation, OkType> && std::convertible_to<std::invoke_result_t<DefaultValue>, std::invoke_result_t<Operation, OkType>>)
        constexpr std::invoke_result_t<Operation, OkType> mapOrElse(
            DefaultValue&& defaultValue, Operation&& operation
        ) const& noexcept(noexcept(operation(std::declval<OkType>())) && noexcept(defaultValue())) {
            if (this->isOk()) {
                return operation(this->unwrap());
            }
            else {
                return defaultValue();
            }
        }

        /// @brief Maps the Ok value to a new value using an operation
        /// @param defaultValue the operation to perform if the Result is Err
        /// @param operation the operation to map the Ok value with
        /// @return the mapped Ok value if the Result is Ok, otherwise the result of the operation
        template <class DefaultValue, class Operation>
            requires(std::invocable<DefaultValue> && std::invocable<Operation> && std::convertible_to<std::invoke_result_t<DefaultValue>, std::invoke_result_t<Operation>>)
        constexpr std::invoke_result_t<Operation> mapOrElse(
            DefaultValue&& defaultValue, Operation&& operation
        ) noexcept(noexcept(operation()) && noexcept(defaultValue())) {
            if (this->isOk()) {
                return operation();
            }
            else {
                return defaultValue();
            }
        }

        /// @brief Maps the Err value to a new Err value using an operation
        /// @param operation the operation to map the Err value with
        /// @return a new Result with the Ok value if the Result is Ok, otherwise the mapped Err value
        template <class Operation>
            requires std::invocable<Operation, ErrType>
        constexpr Result<OkType, std::invoke_result_t<Operation, ErrType>> mapErr(Operation&& operation
        ) && noexcept(noexcept(operation(std::declval<ErrType>()))) {
            if (this->isOk()) {
                return std::move(*this).asOk();
            }
            else {
                return Err(operation(std::move(*this).unwrapErr()));
            }
        }

        /// @brief Maps the Err value to a new Err value using an operation
        /// @param operation the operation to map the Err value with
        /// @return a new Result with the Ok value if the Result is Ok, otherwise the mapped Err value
        template <class Operation>
            requires std::invocable<Operation, ErrType>
        constexpr Result<OkType, std::invoke_result_t<Operation, ErrType>> mapErr(Operation&& operation
        ) const& noexcept(noexcept(operation(std::declval<ErrType>()))) {
            if (this->isOk()) {
                return this->asOk();
            }
            else {
                return Err(operation(this->unwrapErr()));
            }
        }

        /// @brief Maps the Err value to a new Err value using an operation
        /// @param operation the operation to map the Err value with
        /// @return a new Result with the Ok value if the Result is Ok, otherwise the mapped Err value
        template <class Operation>
            requires std::invocable<Operation>
        constexpr Result<OkType, std::invoke_result_t<Operation>> mapErr(Operation&& operation
        ) && noexcept(noexcept(operation())) {
            if (this->isOk()) {
                return std::move(*this).asOk();
            }
            else {
                return Err(operation());
            }
        }

        /// @brief Maps the Err value to a new Err value using an operation
        /// @param operation the operation to map the Err value with
        /// @return a new Result with the Ok value if the Result is Ok, otherwise the mapped Err value
        template <class Operation>
            requires std::invocable<Operation>
        constexpr Result<OkType, std::invoke_result_t<Operation>> mapErr(Operation&& operation
        ) const& noexcept(noexcept(operation())) {
            if (this->isOk()) {
                return this->asOk();
            }
            else {
                return Err(operation());
            }
        }

        /// @brief Inspects the Ok value with an operation
        /// @param operation the operation to call the Ok value with
        /// @return the Result itself
        template <class Fn>
            requires(!std::same_as<OkType, void> && std::invocable<Fn, std::add_lvalue_reference_t<std::add_const_t<OkType>>>)
        constexpr Result<OkType, ErrType>& inspect(Fn&& operation
        ) noexcept(noexcept(operation(std::declval<OkType const&>()))) {
            this->inspectInternal(operation);
            return *this;
        }

        /// @brief Inspects the Err value with an operation
        /// @param operation the operation to call the Err value with
        /// @return the Result itself
        template <class Fn>
            requires(!std::same_as<ErrType, void> && std::invocable<Fn, std::add_lvalue_reference_t<std::add_const_t<ErrType>>>)
        constexpr Result<OkType, ErrType>& inspectErr(Fn&& operation
        ) noexcept(noexcept(operation(std::declval<ErrType const&>()))) {
            this->inspectInternalErr(operation);
            return *this;
        }

        /// @brief Returns the other Result if this Result is Ok, otherwise returns this Result
        /// @param other the other Result to return if this Result is Ok
        /// @return the other Result if this Result is Ok, otherwise this Result
        template <class OkType2>
        constexpr Result<OkType2, ErrType> and_(Result<OkType2, ErrType>&& other) && noexcept {
            if (this->isOk()) {
                return std::move(other);
            }
            else {
                return (*this).asErr();
            }
        }

        /// @brief Returns the other Result if this Result is Ok, otherwise returns this Result
        /// @param other the other Result to return if this Result is Ok
        /// @return the other Result if this Result is Ok, otherwise this Result
        template <class OkType2>
        constexpr Result<OkType2, ErrType> and_(Result<OkType2, ErrType>&& other) const& noexcept {
            if (this->isOk()) {
                return std::move(other);
            }
            else {
                return this->asErr();
            }
        }

        /// @brief Returns the result of an operation if this Result is Ok, otherwise returns this Result
        /// @param operation the operation to perform if this Result is Ok
        /// @return the result of the operation if this Result is Ok, otherwise this Result
        template <class Operation>
            requires(std::invocable<Operation, OkType> && IsResult<std::invoke_result_t<Operation, OkType>> && std::convertible_to<ErrType, impl::ResultErrType<std::invoke_result_t<Operation, OkType>>>)
        constexpr std::invoke_result_t<Operation, OkType> andThen(Operation&& operation
        ) && noexcept(noexcept(operation(std::declval<OkType>()))) {
            if (this->isOk()) {
                return operation(std::move(*this).unwrap());
            }
            else {
                return (*this).asErr();
            }
        }

        /// @brief Returns the result of an operation if this Result is Ok, otherwise returns this Result
        /// @param operation the operation to perform if this Result is Ok
        /// @return the result of the operation if this Result is Ok, otherwise this Result
        template <class Operation>
            requires(std::invocable<Operation, OkType> && IsResult<std::invoke_result_t<Operation, OkType>> && std::convertible_to<ErrType, impl::ResultErrType<std::invoke_result_t<Operation, OkType>>>)
        constexpr std::invoke_result_t<Operation, OkType> andThen(Operation&& operation
        ) const& noexcept(noexcept(operation(std::declval<OkType>()))) {
            if (this->isOk()) {
                return operation(this->unwrap());
            }
            else {
                return this->asErr();
            }
        }

        /// @brief Returns the result of an operation if this Result is Ok, otherwise returns this Result
        /// @param operation the operation to perform if this Result is Ok
        /// @return the result of the operation if this Result is Ok, otherwise this Result
        template <class Operation>
            requires(std::invocable<Operation> && IsResult<std::invoke_result_t<Operation>> && std::convertible_to<ErrType, impl::ResultErrType<std::invoke_result_t<Operation>>>)
        constexpr std::invoke_result_t<Operation> andThen(Operation&& operation
        ) && noexcept(noexcept(operation())) {
            if (this->isOk()) {
                return operation();
            }
            else {
                return (*this).asErr();
            }
        }

        /// @brief Returns the result of an operation if this Result is Ok, otherwise returns this Result
        /// @param operation the operation to perform if this Result is Ok
        /// @return the result of the operation if this Result is Ok, otherwise this Result
        template <class Operation>
            requires(std::invocable<Operation> && IsResult<std::invoke_result_t<Operation>> && std::convertible_to<ErrType, impl::ResultErrType<std::invoke_result_t<Operation>>>)
        constexpr std::invoke_result_t<Operation> andThen(Operation&& operation
        ) const& noexcept(noexcept(operation())) {
            if (this->isOk()) {
                return operation();
            }
            else {
                return this->asErr();
            }
        }

        /// @brief Returns the other Result if this Result is Err, otherwise returns this Result
        /// @param other the other Result to return if this Result is Err
        /// @return the other Result if this Result is Err, otherwise this Result
        template <class ErrType2>
        constexpr Result<OkType, ErrType2> or_(Result<OkType, ErrType2>&& other) && noexcept {
            if (this->isOk()) {
                return std::move(*this).asOk();
            }
            else {
                return std::move(other);
            }
        }

        /// @brief Returns the other Result if this Result is Err, otherwise returns this Result
        /// @param other the other Result to return if this Result is Err
        /// @return the other Result if this Result is Err, otherwise this Result
        template <class ErrType2>
        constexpr Result<OkType, ErrType2> or_(Result<OkType, ErrType2>&& other) const& noexcept {
            if (this->isOk()) {
                return this->asOk();
            }
            else {
                return std::move(other);
            }
        }

        /// @brief Returns the result of an operation if this Result is Err, otherwise returns this Result
        /// @param operation the operation to perform if this Result is Err
        /// @return the result of the operation if this Result is Err, otherwise this Result
        template <class Operation>
            requires(std::invocable<Operation, ErrType> && IsResult<std::invoke_result_t<Operation, ErrType>> && std::convertible_to<OkType, impl::ResultOkType<std::invoke_result_t<Operation, ErrType>>>)
        constexpr std::invoke_result_t<Operation, ErrType> orElse(Operation&& operation
        ) && noexcept(noexcept(operation(std::declval<ErrType>()))) {
            if (this->isOk()) {
                return std::move(*this).asOk();
            }
            else {
                return operation(std::move(*this).unwrapErr());
            }
        }

        /// @brief Returns the result of an operation if this Result is Err, otherwise returns this Result
        /// @param operation the operation to perform if this Result is Err
        /// @return the result of the operation if this Result is Err, otherwise this Result
        template <class Operation>
            requires(std::invocable<Operation, ErrType> && IsResult<std::invoke_result_t<Operation, ErrType>> && std::convertible_to<OkType, impl::ResultOkType<std::invoke_result_t<Operation, ErrType>>>)
        constexpr std::invoke_result_t<Operation, ErrType> orElse(Operation&& operation
        ) const& noexcept(noexcept(operation(std::declval<ErrType>()))) {
            if (this->isOk()) {
                return this->asOk();
            }
            else {
                return operation(this->unwrapErr());
            }
        }

        /// @brief Returns the result of an operation if this Result is Err, otherwise returns this Result
        /// @param operation the operation to perform if this Result is Err
        /// @return the result of the operation if this Result is Err, otherwise this Result
        template <class Operation>
            requires(std::invocable<Operation> && IsResult<std::invoke_result_t<Operation>> && std::convertible_to<OkType, impl::ResultOkType<std::invoke_result_t<Operation>>>)
        constexpr std::invoke_result_t<Operation> orElse(Operation&& operation
        ) && noexcept(noexcept(operation())) {
            if (this->isOk()) {
                return std::move(*this).asOk();
            }
            else {
                return operation();
            }
        }

        /// @brief Returns the result of an operation if this Result is Err, otherwise returns this Result
        /// @param operation the operation to perform if this Result is Err
        /// @return the result of the operation if this Result is Err, otherwise this Result
        template <class Operation>
            requires(std::invocable<Operation> && IsResult<std::invoke_result_t<Operation>> && std::convertible_to<OkType, impl::ResultOkType<std::invoke_result_t<Operation>>>)
        constexpr std::invoke_result_t<Operation> orElse(Operation&& operation
        ) const& noexcept(noexcept(operation())) {
            if (this->isOk()) {
                return this->asOk();
            }
            else {
                return operation();
            }
        }

        /// @brief Transposes the Result from Result<std::optional<OkType>, ErrType> to
        /// std::optional<Result<OkType, ErrType>>
        /// @return std::nullopt if Ok value is empty, otherwise the Result wrapped in an optional
        constexpr std::optional<Result<impl::OptionalType<OkType>, ErrType>> transpose(
        ) && noexcept(std::is_nothrow_move_constructible_v<OkType> && std::is_nothrow_move_constructible_v<ErrType>)
            requires(impl::IsOptional<OkType>)
        {
            if (this->isOk()) {
                auto res = (*this).unwrap();
                if (res.has_value()) {
                    return Ok(std::move(res).value());
                }
                else {
                    return std::nullopt;
                }
            }
            else {
                return std::move(*this).asErr();
            }
        }

        /// @brief Transposes the Result from Result<std::optional<OkType>, ErrType> to
        /// std::optional<Result<OkType, ErrType>>
        /// @return std::nullopt if Ok value is empty, otherwise the Result wrapped in an optional
        constexpr std::optional<Result<impl::OptionalType<OkType>, ErrType>> transpose(
        ) const& noexcept(std::is_nothrow_move_constructible_v<OkType> && std::is_nothrow_move_constructible_v<ErrType>)
            requires(impl::IsOptional<OkType>)
        {
            if (this->isOk()) {
                auto res = this->unwrap();
                if (res.has_value()) {
                    return Ok(std::move(res).value());
                }
                else {
                    return std::nullopt;
                }
            }
            else {
                return this->asErr();
            }
        }

        /// @brief Flattens the Result from Result<Result<OkType, ErrType>, ErrType> to
        /// Result<OkType, ErrType>
        /// @return the inner Result if the Result is Ok, otherwise the outer Result
        constexpr Result<impl::ResultOkType<OkType>, ErrType> flatten(
        ) && noexcept(std::is_nothrow_move_constructible_v<OkType> && std::is_nothrow_move_constructible_v<ErrType>)
            requires(IsResult<OkType> && std::same_as<ErrType, impl::ResultErrType<OkType>>)
        {
            if (this->isOk()) {
                return std::move(*this).unwrap();
            }
            else {
                return std::move(*this).asErr();
            }
        }

        /// @brief Flattens the Result from Result<Result<OkType, ErrType>, ErrType> to
        /// Result<OkType, ErrType>
        /// @return the inner Result if the Result is Ok, otherwise the outer Result
        constexpr Result<impl::ResultOkType<OkType>, ErrType> flatten(
        ) const& noexcept(std::is_nothrow_move_constructible_v<OkType> && std::is_nothrow_move_constructible_v<ErrType>)
            requires(IsResult<OkType> && std::same_as<ErrType, impl::ResultErrType<OkType>>)
        {
            if (this->isOk()) {
                return this->unwrap();
            }
            else {
                return this->asErr();
            }
        }
    };

    namespace impl {
        /// @brief Returns true if the Result is equal to an Ok value
        /// @param ok the Ok value to compare against
        /// @param result the Result to compare against
        /// @return true if the Result is Ok and the Ok value is equal
        template <class OkType, class ErrType, class OkType2>
        constexpr bool operator==(
            OkContainer<OkType2> const& ok, Result<OkType, ErrType> const& result
        ) noexcept {
            return result == ok;
        }

        /// @brief Returns true if the Result is equal to an Err value
        /// @param err the Err value to compare against
        /// @param result the Result to compare against
        /// @return true if the Result is Err and the Err value is equal
        template <class OkType, class ErrType, class ErrType2>
        constexpr bool operator==(
            ErrContainer<ErrType2> const& err, Result<OkType, ErrType> const& result
        ) noexcept {
            return result == err;
        }

        /// @brief Returns true if the Result is not equal to an Ok value
        /// @param ok the Ok value to compare against
        /// @param result the Result to compare against
        /// @return true if the Result is not Ok or the Ok value is not equal
        template <class OkType, class ErrType, class OkType2>
        constexpr bool operator!=(
            OkContainer<OkType2> const& ok, Result<OkType, ErrType> const& result
        ) noexcept {
            return result != ok;
        }

        /// @brief Returns true if the Result is not equal to an Err value
        /// @param err the Err value to compare against
        /// @param result the Result to compare against
        /// @return true if the Result is not Err or the Err value is not equal
        template <class OkType, class ErrType, class ErrType2>
        constexpr bool operator!=(
            ErrContainer<ErrType2> const& err, Result<OkType, ErrType> const& result
        ) noexcept {
            return result != err;
        }

        template <class OkType, class ErrType>
        constexpr Result<OkType&, ErrType&> ResultData<OkType, ErrType>::asRef() noexcept {
            if (auto* ptr = std::get_if<0>(&m_data)) {
                return Ok(*ptr);
            }
            else {
                return Err(*std::get_if<1>(&m_data));
            }
        }

        template <class ErrType>
        constexpr Result<void, ErrType&> ResultData<void, ErrType>::asRef() noexcept {
            if (this->isOk()) {
                return Ok();
            }
            else {
                return Err(*std::get_if<1>(&m_data));
            }
        }

        template <class OkType>
        constexpr Result<OkType&, void> ResultData<OkType, void>::asRef() noexcept {
            if (auto* ptr = std::get_if<0>(&m_data)) {
                return Ok(*ptr);
            }
            else {
                return Err();
            }
        }

        constexpr Result<void, void> ResultData<void, void>::asRef() noexcept {
            if (this->isOk()) {
                return Ok();
            }
            else {
                return Err();
            }
        }

        template <class OkType, class ErrType>
        constexpr Result<OkType const&, ErrType const&> ResultData<OkType, ErrType>::asConst(
        ) const noexcept {
            if (auto* ptr = std::get_if<0>(&m_data)) {
                return Ok(*ptr);
            }
            else {
                return Err(*std::get_if<1>(&m_data));
            }
        }

        template <class ErrType>
        constexpr Result<void, ErrType const&> ResultData<void, ErrType>::asConst() const noexcept {
            if (this->isOk()) {
                return Ok();
            }
            else {
                return Err(*std::get_if<1>(&m_data));
            }
        }

        template <class OkType>
        constexpr Result<OkType const&, void> ResultData<OkType, void>::asConst() const noexcept {
            if (auto* ptr = std::get_if<0>(&m_data)) {
                return Ok(*ptr);
            }
            else {
                return Err();
            }
        }

        constexpr Result<void, void> ResultData<void, void>::asConst() const noexcept {
            if (this->isOk()) {
                return Ok();
            }
            else {
                return Err();
            }
        }

        template <class OkType, class ErrType>
        constexpr Result<std::remove_reference_t<OkType>, ErrType> ResultData<OkType, ErrType>::copied(
        ) const noexcept(std::is_nothrow_copy_constructible_v<OkType>)
            requires(std::is_reference_v<OkType>)
        {
            if (auto* ptr = std::get_if<0>(&m_data)) {
                return Ok(ptr->get());
            }
            else {
                return Err(*std::get_if<1>(&m_data));
            }
        }

        template <class ErrType>
        constexpr Result<void, ErrType> ResultData<void, ErrType>::copied() const noexcept {
            if (this->isOk()) {
                return Ok();
            }
            else {
                return Err(*std::get_if<1>(&m_data));
            }
        }

        template <class OkType>
        constexpr Result<std::remove_reference_t<OkType>, void> ResultData<OkType, void>::copied() const
            noexcept(std::is_nothrow_copy_constructible_v<OkType>)
            requires(std::is_reference_v<OkType>)
        {
            if (auto* ptr = std::get_if<0>(&m_data)) {
                return Ok(ptr->get());
            }
            else {
                return Err();
            }
        }

        constexpr Result<void, void> ResultData<void, void>::copied() const noexcept {
            if (this->isOk()) {
                return Ok();
            }
            else {
                return Err();
            }
        }
    }
}

#endif // GEODE_RESULT_HPP
