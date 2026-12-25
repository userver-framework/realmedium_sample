#include "parse_request.hpp"

#include <string>
#include <string_view>

#include <userver/formats/json/serialize.hpp>
#include <userver/server/http/http_error.hpp>

#include "utils/make_error.hpp"

namespace real_medium::handlers::detail {

namespace {

struct ErrorBody {
    static constexpr bool kIsExternalBodyFormatted = true;

    std::string GetExternalBody() const {
        return userver::formats::json::ToString(utils::error::MakeError(field, message));
    }

    std::string_view field;
    std::string_view message;
};

[[noreturn]] void ThrowInvalidField(std::string_view field, std::string_view message) {
    using userver::server::handlers::ExtraHeaders;
    using userver::server::handlers::HandlerErrorCode;
    using userver::server::http::CustomHandlerException;
    using userver::server::http::HttpStatus;

    throw CustomHandlerException(
        HandlerErrorCode::kClientError,
        HttpStatus::kUnprocessableEntity,
        ErrorBody{field, message},
        ExtraHeaders{{{"Content-Type", "application/json"}}}
    );
}

std::string_view RelativeFieldPath(std::string_view payload_path, std::string_view field_path) {
    if (!field_path.starts_with(payload_path)) return {};
    field_path.remove_prefix(payload_path.size());
    if (!field_path.starts_with('.')) return {};
    field_path.remove_prefix(1);
    return field_path;
}

std::string_view TopLevelField(std::string_view path) { return path.substr(0, path.find_first_of(".[")); }

}  // namespace

void RejectRequestField(
    const userver::formats::json::Value& payload,
    const userver::formats::json::MemberMissingException& error
) {
    const auto path = RelativeFieldPath(payload.GetPath(), error.GetPath());
    if (path.empty()) throw;
    ThrowInvalidField(TopLevelField(path), "Field is missing");
}

void RejectRequestField(
    const userver::formats::json::Value& payload,
    const userver::formats::json::TypeMismatchException& error
) {
    const auto path = RelativeFieldPath(payload.GetPath(), error.GetPath());
    // Explicit null was treated as missing by the optional fields before they became required.
    if (path.empty() || path != TopLevelField(path) || !payload[path].IsNull()) throw;
    ThrowInvalidField(path, "Field is missing");
}

void RejectRequestBody() {
    // Chaotic's validator exceptions do not expose a structured field path.
    ThrowInvalidField("body", "Invalid input data");
}

}  // namespace real_medium::handlers::detail
