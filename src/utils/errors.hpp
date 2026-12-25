#pragma once

#include <string>
#include <string_view>

#include <userver/server/handlers/exceptions.hpp>

namespace real_medium::utils::error {

std::string MakeError(std::string_view field, std::string_view message);

/// A field validation error that handlers return with HTTP 422.
class ValidationException
    : public userver::server::handlers::ExceptionWithCode<userver::server::handlers::HandlerErrorCode::kClientError> {
public:
    ValidationException(std::string_view field, std::string_view message);

    std::string GetResponseBody() const;

private:
    std::string field_;
    std::string message_;
};

class SlugifyException
    : public userver::server::handlers::ExceptionWithCode<userver::server::handlers::HandlerErrorCode::kClientError> {
public:
    using BaseType::BaseType;
};

}  // namespace real_medium::utils::error
