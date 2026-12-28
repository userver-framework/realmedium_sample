#pragma once

#include <memory>
#include <optional>
#include <string>
#include <vector>

#include <userver/storages/postgres/postgres_fwd.hpp>

#include <docs/api/api.hpp>

namespace real_medium::models {
struct FullArticleInfo;
}  // namespace real_medium::models

namespace real_medium::dto {

handlers::SingleArticleResponse ToArticleResponse(const userver::storages::postgres::ResultSet& result);

handlers::Article ToArticle(const models::FullArticleInfo& model, const std::optional<std::string>& user_id);

handlers::MultipleArticlesResponse ToArticlesResponse(
    const std::vector<std::shared_ptr<const models::FullArticleInfo>>& articles,
    const std::optional<std::string>& user_id
);

}  // namespace real_medium::dto
