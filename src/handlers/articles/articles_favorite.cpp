#include "articles_favorite.hpp"

#include <userver/formats/json/serialize_container.hpp>

#include "auth/request_context.hpp"
#include "db/sql.hpp"
#include "dto/article.hpp"
#include "models/article.hpp"

namespace real_medium::handlers::articles_favorite::post {

userver::formats::json::Value Handler::HandleRequestJsonThrow(
    const userver::server::http::HttpRequest& request,
    const userver::formats::json::Value&,
    userver::server::request::RequestContext& context
) const {
    auto& user_id = context.GetData(auth::kUserId);
    auto& slug = request.GetPathArg("slug");

    auto transaction = GetPg().Begin(
        "favorite_article_transaction",
        userver::storages::postgres::ClusterHostType::kMaster,
        userver::storages::postgres::Transaction::RW
    );

    auto res = transaction.Execute(sql::kInsertFavoritePair, user_id, slug);

    if (!res.IsEmpty()) {
        auto article_id = res.AsSingleRow<std::string>();

        transaction.Execute(sql::kIncrementFavoritesCount, article_id);
        transaction.Commit();
    }

    const auto get_article_res = GetPg().Execute(
        userver::storages::postgres::ClusterHostType::kSlave,
        real_medium::sql::kGetArticleWithAuthorProfileBySlug,
        slug,
        user_id
    );

    if (get_article_res.IsEmpty()) {
        request.SetResponseStatus(userver::server::http::HttpStatus::kNotFound);
        return {};
    }

    userver::formats::json::ValueBuilder builder;
    builder["article"] = dto::ToArticle(get_article_res.AsSingleRow<models::TaggedArticleWithProfile>());
    return builder.ExtractValue();
}

}  // namespace real_medium::handlers::articles_favorite::post
