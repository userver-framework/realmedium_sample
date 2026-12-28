#pragma once

#include <string>
#include <tuple>
#include <unordered_set>

#include <userver/storages/postgres/io/chrono.hpp>
#include <userver/storages/postgres/io/pg_types.hpp>

#include "user.hpp"

namespace real_medium::models {
using ArticleId = std::string;

struct FullArticleInfo {
    ArticleId articleId;
    std::string title;
    std::string slug;
    std::string description;
    std::string body;
    std::unordered_set<std::string> tags;
    userver::storages::postgres::TimePointTz createdAt;
    userver::storages::postgres::TimePointTz updatedAt;
    std::unordered_set<std::string> articleFavoritedByUserIds;
    std::unordered_set<std::string> articleFavoritedByUsernames;
    std::unordered_set<std::string> authorFollowedByUsersIds;
    User authorInfo;

    auto Introspect() {
        return std::tie(
            articleId,
            title,
            slug,
            description,
            body,
            tags,
            createdAt,
            updatedAt,
            articleFavoritedByUserIds,
            articleFavoritedByUsernames,
            authorFollowedByUsersIds,
            authorInfo
        );
    }
};

}  // namespace real_medium::models

namespace userver::storages::postgres::io {

template <>
struct CppToUserPg<real_medium::models::FullArticleInfo> {
    static constexpr DBTypeName postgres_name{"real_medium.full_article_info"};
};

}  // namespace userver::storages::postgres::io
