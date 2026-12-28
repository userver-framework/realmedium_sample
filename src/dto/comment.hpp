#pragma once

#include <optional>
#include <string>

#include <userver/storages/postgres/postgres_fwd.hpp>

#include <docs/api/api.hpp>

namespace real_medium::models {
struct CachedComment;
}  // namespace real_medium::models

namespace real_medium::dto {

handlers::Comment ToComment(const userver::storages::postgres::Row& row);

handlers::Comment ToComment(const models::CachedComment& comment, const std::optional<std::string>& user_id);

}  // namespace real_medium::dto
