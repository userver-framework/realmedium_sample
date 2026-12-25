#pragma once

#include <userver/chaotic/exception.hpp>
#include <userver/formats/json/exception.hpp>
#include <userver/formats/json/value.hpp>

namespace real_medium::handlers {

namespace detail {

[[noreturn]] void RejectRequestField(
    const userver::formats::json::Value& payload,
    const userver::formats::json::MemberMissingException& error
);

[[noreturn]] void RejectRequestField(
    const userver::formats::json::Value& payload,
    const userver::formats::json::TypeMismatchException& error
);

[[noreturn]] void RejectRequestBody();

}  // namespace detail

/// Parse a JSON payload using its Chaotic schema and report field validation errors as HTTP 422.
template <typename T>
T ParseRequest(const userver::formats::json::Value& payload) {
    payload.CheckNotMissing();
    try {
        return payload.As<T>();
    } catch (const userver::formats::json::MemberMissingException& error) {
        handlers::detail::RejectRequestField(payload, error);
    } catch (const userver::formats::json::TypeMismatchException& error) {
        handlers::detail::RejectRequestField(payload, error);
    } catch (const userver::chaotic::Error<userver::formats::json::Value>&) {
        handlers::detail::RejectRequestBody();
    }
}

}  // namespace real_medium::handlers
