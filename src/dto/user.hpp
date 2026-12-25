#pragma once

#include <string>

#include <docs/api/api.hpp>

namespace real_medium::models {
struct User;
}

namespace real_medium::dto {

handlers::User ToUser(const models::User& user, std::string token);

}  // namespace real_medium::dto
