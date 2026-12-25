#pragma once

#include <optional>
#include <string>

#include <docs/api/api.hpp>

namespace real_medium::models {
struct FullArticleInfo;
struct TaggedArticleWithProfile;
}  // namespace real_medium::models

namespace real_medium::dto {

handlers::Article ToArticle(models::TaggedArticleWithProfile model);

handlers::Article ToArticle(const models::FullArticleInfo& model, const std::optional<std::string>& user_id);

}  // namespace real_medium::dto
