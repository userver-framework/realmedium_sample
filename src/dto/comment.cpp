#include "comment.hpp"

#include <cstdint>

#include <userver/storages/postgres/io/chrono.hpp>
#include <userver/storages/postgres/row.hpp>
#include <userver/utils/datetime/timepoint_tz.hpp>

#include "models/comment.hpp"
#include "models/profile.hpp"

namespace real_medium::dto {

handlers::Comment ToComment(const userver::storages::postgres::Row& row) {
    using userver::storages::postgres::TimePointTz;
    return {
        .id = row["comment_id"].As<std::int32_t>(),
        .createdAt = userver::utils::datetime::TimePointTz{row["created_at"].As<TimePointTz>().GetUnderlying()},
        .updatedAt = userver::utils::datetime::TimePointTz{row["updated_at"].As<TimePointTz>().GetUnderlying()},
        .body = row["body"].As<std::string>(),
        .author = row["author"].As<handlers::Profile>(),
    };
}

handlers::Comment ToComment(const models::CachedComment& comment, const std::optional<std::string>& user_id) {
    return {
        .id = comment.id,
        .createdAt = userver::utils::datetime::TimePointTz{comment.created_at.GetUnderlying()},
        .updatedAt = userver::utils::datetime::TimePointTz{comment.updated_at.GetUnderlying()},
        .body = comment.body,
        .author = {
            .username = comment.author.username,
            .bio = comment.author.bio,
            .image = comment.author.image,
            .following = user_id && comment.following.contains(*user_id),
        },
    };
}

}  // namespace real_medium::dto
