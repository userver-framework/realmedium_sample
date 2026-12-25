#pragma once

#include <optional>
#include <string>

#include <docs/api/api.hpp>

namespace real_medium::models {
struct Comment;
struct CachedComment;
}  // namespace real_medium::models

namespace real_medium::dto {

handlers::Comment ToComment(models::Comment comment);

handlers::Comment ToComment(const models::CachedComment& comment, const std::optional<std::string>& user_id);

}  // namespace real_medium::dto
