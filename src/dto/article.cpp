#include "article.hpp"

#include <cstdint>
#include <utility>
#include <vector>

#include <userver/utils/datetime/timepoint_tz.hpp>

#include "models/article.hpp"

namespace real_medium::dto {

handlers::Article ToArticle(models::TaggedArticleWithProfile model) {
    return {
        .slug = std::move(model.slug),
        .title = std::move(model.title),
        .description = std::move(model.description),
        .body = std::move(model.body),
        .tags = std::move(model.tags).value_or(std::vector<std::string>{}),
        .createdAt = userver::utils::datetime::TimePointTz{model.createdAt.GetUnderlying()},
        .updatedAt = userver::utils::datetime::TimePointTz{model.updatedAt.GetUnderlying()},
        .favorited = model.isFavorited,
        .favoritesCount = model.favoritesCount,
        .author = std::move(model.authorProfile),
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
        .author =
            handlers::Profile{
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
