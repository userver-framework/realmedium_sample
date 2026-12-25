#include "comment.hpp"

#include <utility>

#include <userver/utils/datetime/timepoint_tz.hpp>

#include "models/comment.hpp"

namespace real_medium::dto {

handlers::Comment ToComment(models::Comment comment) {
    return {
        .id = comment.id,
        .createdAt = userver::utils::datetime::TimePointTz{comment.created_at.GetUnderlying()},
        .updatedAt = userver::utils::datetime::TimePointTz{comment.updated_at.GetUnderlying()},
        .body = std::move(comment.body),
        .author = std::move(comment.author),
    };
}

handlers::Comment ToComment(const models::CachedComment& comment, const std::optional<std::string>& user_id) {
    return {
        .id = comment.id,
        .createdAt = userver::utils::datetime::TimePointTz{comment.created_at.GetUnderlying()},
        .updatedAt = userver::utils::datetime::TimePointTz{comment.updated_at.GetUnderlying()},
        .body = comment.body,
        .author =
            {
                .username = comment.author.username,
                .bio = comment.author.bio,
                .image = comment.author.image,
                .following = user_id && comment.following.contains(*user_id),
            },
    };
}

}  // namespace real_medium::dto
