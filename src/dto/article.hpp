#pragma once

#include <memory>
#include <optional>
#include <string>
#include <vector>

#include <docs/api/api.hpp>

namespace real_medium::models {
struct FullArticleInfo;
struct TaggedArticleWithProfile;
}  // namespace real_medium::models

namespace real_medium::dto {

handlers::Article ToArticle(models::TaggedArticleWithProfile model);

handlers::Article ToArticle(const models::FullArticleInfo& model, const std::optional<std::string>& user_id);

handlers::MultipleArticlesResponse ToArticlesResponse(
    const std::vector<std::shared_ptr<const models::FullArticleInfo>>& articles,
    const std::optional<std::string>& user_id
);

}  // namespace real_medium::dto
