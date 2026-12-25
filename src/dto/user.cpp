#include "user.hpp"

#include <optional>
#include <utility>

#include <userver/formats/json/raw_string.hpp>
#include <userver/formats/json/string_builder.hpp>

#include "models/user.hpp"

namespace real_medium::dto {
namespace {

// Chaotic omits unset optional fields. These two fields must emit JSON null.
userver::formats::json::RawString ToNullableString(const std::optional<std::string>& value) {
    userver::formats::json::StringBuilder body;
    userver::formats::serialize::WriteToStream(value, body);
    return userver::formats::json::RawString{body.GetString()};
}

}  // namespace

handlers::User ToUser(const models::User& user, std::string token) {
    return {
        .email = user.email,
        .username = user.username,
        .bio = ToNullableString(user.bio),
        .image = ToNullableString(user.image),
        .token = std::move(token),
    };
}

}  // namespace real_medium::dto
