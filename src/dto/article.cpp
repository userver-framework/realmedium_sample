#include "article.hpp"

#include <cstdint>
#include <vector>

#include <userver/storages/postgres/exceptions.hpp>
#include <userver/storages/postgres/io/chrono.hpp>
#include <userver/storages/postgres/result_set.hpp>
#include <userver/utils/datetime/timepoint_tz.hpp>

#include "models/article.hpp"
#include "models/profile.hpp"

namespace real_medium::dto {

handlers::SingleArticleResponse ToArticleResponse(const userver::storages::postgres::ResultSet& result) {
    using userver::storages::postgres::TimePointTz;
    if (result.Size() != 1) {
        throw userver::storages::postgres::NonSingleRowResultSet{result.Size()};
    }

    const auto row = result.Front();
    return {
        .article = {
            .slug = row["slug"].As<std::string>(),
            .title = row["title"].As<std::string>(),
            .description = row["description"].As<std::string>(),
            .body = row["body"].As<std::string>(),
            .tags = row["tags"].As<std::optional<std::vector<std::string>>>().value_or(std::vector<std::string>{}),
            .createdAt = userver::utils::datetime::TimePointTz{row["created_at"].As<TimePointTz>().GetUnderlying()},
            .updatedAt = userver::utils::datetime::TimePointTz{row["updated_at"].As<TimePointTz>().GetUnderlying()},
            .favorited = row["favorited"].As<bool>(),
            .favoritesCount = row["favorites_count"].As<std::int64_t>(),
            .author = row["author"].As<handlers::Profile>(),
        }
    };
}

handlers::Article ToArticle(const models::FullArticleInfo& model, const std::optional<std::string>& user_id) {
    return {
        .slug = model.slug,
        .title = model.title,
        .description = model.description,
        .body = model.body,
        .tags = std::vector<std::string>(model.tags.begin(), model.tags.end()),
        .createdAt = userver::utils::datetime::TimePointTz{model.createdAt.GetUnderlying()},
        .updatedAt = userver::utils::datetime::TimePointTz{model.updatedAt.GetUnderlying()},
        .favorited = user_id && model.articleFavoritedByUserIds.contains(*user_id),
        .favoritesCount = static_cast<std::int64_t>(model.articleFavoritedByUsernames.size()),
        .author = handlers::Profile{
            .username = model.authorInfo.username,
            .bio = model.authorInfo.bio,
            .image = model.authorInfo.image,
            .following = user_id && model.authorFollowedByUsersIds.contains(*user_id),
        },
    };
}

handlers::MultipleArticlesResponse ToArticlesResponse(
    const std::vector<std::shared_ptr<const models::FullArticleInfo>>& articles,
    const std::optional<std::string>& user_id
) {
    handlers::MultipleArticlesResponse response;
    response.articles.reserve(articles.size());
    for (const auto& article : articles) {
        response.articles.push_back(ToArticle(*article, user_id));
    }
    response.articlesCount = static_cast<std::int64_t>(response.articles.size());
    return response;
}

}  // namespace real_medium::dto
