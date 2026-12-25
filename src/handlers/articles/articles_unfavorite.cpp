#include "articles_unfavorite.hpp"

#include "auth/request_context.hpp"
#include "db/sql.hpp"
#include "dto/article.hpp"
#include "models/article.hpp"

namespace real_medium::handlers::articles_favorite::del {

std::string Handler::HandleApiRequest(
    const userver::server::http::HttpRequest& request,
    userver::server::request::RequestContext& context
) const {
    auto& user_id = context.GetData(auth::kUserId);
    auto& slug = request.GetPathArg("slug");

    auto transaction = GetPg().Begin(
        "unfavorite_article_transaction",
        userver::storages::postgres::ClusterHostType::kMaster,
        userver::storages::postgres::Transaction::RW
    );

    auto res = transaction.Execute(sql::kDeleteFavoritePair, user_id, slug);

    if (!res.IsEmpty()) {
        auto article_id = res.AsSingleRow<std::string>();

        transaction.Execute(sql::kDecrementFavoritesCount, article_id);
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
        return "null";
    }

    return ToJsonString(
        SingleArticleResponse{
            .article = dto::ToArticle(get_article_res.AsSingleRow<models::TaggedArticleWithProfile>())
        }
    );
}

}  // namespace real_medium::handlers::articles_favorite::del
