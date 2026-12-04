#pragma once
#include "core/config.hpp"
VX_NAMESPACE_BEGIN(vexa::time)


template<class T> concept DurationConcept = (
    requires { typename T::vexa_time_Duration; }
);

template<class T> concept TimePointConcept = (
    requires { typename T::vexa_time_TimePoint; }
);



template<typename ValueType, uint64 t_ratio>
requires (NumericConcept<ValueType> && t_ratio > 0)
class VX_NODISCARD Duration;


template<class DurationType>
class VX_NODISCARD TimePoint;



using Nanos = Duration<int64, 1lu>;
using Micros = Duration<int64, 1'000lu>;
using Millis = Duration<fp64, 1'000'000lu>;
using Seconds = Duration<fp64, 1'000'000'000lu>;


using Date = TimePoint<Nanos>;
using LongDate = TimePoint<Millis>;



namespace internal {
    extern void impl_sleep_nanos(uint64 n);

    // @class TimePoint::elapsed somehow needs to get the current time
    extern Nanos impl_now_nanos();
};



// @arg ValueT - the underlying type to store duration as nanoseconds
// @arg t_ratio - nano:1, micro:1000, etc.
template<typename ValueType, uint64 t_ratio>
requires (NumericConcept<ValueType> && t_ratio > 0)
class VX_NODISCARD Duration
{
    ValueType m_nanos = 0;

    constexpr Duration([[maybe_unused]] nullptr_t, ValueType nanos)
        : m_nanos(nanos)
    {}

public:
    // tag type to hint DurationConcept
    using vexa_time_Duration = void;

    using ValueT = ValueType;
    static constexpr auto RATIO = t_ratio;

    // default ctor
    Duration() = delete;

    // explicit ctor
    explicit constexpr Duration(ValueT amount): m_nanos(amount * t_ratio) {}

    // factory ctor
    static constexpr Duration FromNanos(ValueT nanos) { return Duration{nullptr, nanos}; }

    // { +=, -=, +, - } operators for <Duration>s
    constexpr Duration& operator+= (const Duration& duration) {
        m_nanos += duration.m_nanos;  return *this;
    }
    constexpr Duration& operator-= (const Duration& duration) {
        m_nanos -= duration.m_nanos;  return *this;
    }
    constexpr Duration operator+ (const Duration& other) const {
        return Duration{nullptr, m_nanos + other.m_nanos};
    }
    constexpr Duration operator- (const Duration& other) const {
        return Duration{nullptr, m_nanos - other.m_nanos};
    }


    consteval inline uint64 ratio() const { return t_ratio; }
    constexpr inline ValueT amount() const { return m_nanos / VX_CAST<ValueT>(t_ratio); }
    constexpr inline ValueT nanos() const { return m_nanos; }
    constexpr inline ValueT micros() const { return m_nanos / 1'000.0l; }
    constexpr inline ValueT millis() const { return m_nanos / 1'000'000.0l; }
    constexpr inline ValueT seconds() const { return m_nanos / 1'000'000'000.0l; }
};




template<class DurationType>
class VX_NODISCARD TimePoint {
public:
    // tag type to hint DurationConcept
    using vexa_time_TimePoint = void;

    using DurationT = DurationType;

private:
    DurationT m_since_epoch;


public:
    // default ctor
    constexpr TimePoint(): m_since_epoch(0) {};

    // main ctor
    template<DurationConcept DurationT>
    constexpr TimePoint(DurationT dur_since_epoch)
        : m_since_epoch(DurationType::FromNanos(dur_since_epoch.nanos()))
    {}

    // { +=, -=, +, - } operators
    // <Date> += <DurationT>
    constexpr TimePoint& operator+= (DurationT duration) {
        m_since_epoch += duration;
        return *this;
    }
    // <Date> -= <DurationT>
    constexpr TimePoint& operator-= (DurationT duration) {
        m_since_epoch -= duration;
        return *this;
    }
    // <Date> + <DurationT>
    constexpr TimePoint operator+ (DurationT duration) const {
        return {m_since_epoch + duration};
    }
    // <Date> - <DurationT>
    constexpr TimePoint operator- (DurationT duration) const {
        return {m_since_epoch - duration};
    }
    // <Date> - <Date>
    constexpr DurationT operator- (const TimePoint& other) const {
        return DurationT{m_since_epoch - other.m_since_epoch};
    }


    const DurationT& sinceEpoch() const {
        return m_since_epoch;
    }

    DurationT elapsed() const {
        using DurValT = DurationT::ValueT;

        return DurationT::FromNanos(
            VX_CAST<DurValT>(internal::impl_now_nanos().nanos())
            - VX_CAST<DurValT>(m_since_epoch.nanos())
        );
    }
};




template<DurationConcept DurationT>
void sleep(DurationT duration) {
    internal::impl_sleep_nanos(duration.nanos());
}


template<TimePointConcept TimePointT = Date>
TimePointT now() {
    return TimePointT{internal::impl_now_nanos()};
}



VX_NAMESPACE_END(vexa::time)
