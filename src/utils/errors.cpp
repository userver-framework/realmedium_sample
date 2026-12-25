#include "errors.hpp"

#include <docs/api/api.hpp>

namespace real_medium::utils::error {

std::string MakeError(std::string_view field, std::string_view message) {
    handlers::ErrorResponse response;
    response.errors.extra[std::string{field}].emplace_back(message);
    return handlers::ToJsonString(response);
}

ValidationException::ValidationException(std::string_view field, std::string_view message)
    : field_(field), message_(message) {}

std::string ValidationException::GetResponseBody() const { return MakeError(field_, message_); }

}  // namespace real_medium::utils::error
