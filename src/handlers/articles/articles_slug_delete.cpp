#include "articles_slug_delete.hpp"
#include "auth/request_context.hpp"
#include "db/sql.hpp"
#include "dto/article.hpp"
#include "models/article.hpp"
#include "utils/slugify.hpp"

namespace real_medium::handlers::articles_slug::del {

std::string Handler::HandleApiRequest(
    const userver::server::http::HttpRequest& request,
    userver::server::request::RequestContext& context
) const {
    const auto& slug = request.GetPathArg("slug");
    const auto user_id = context.GetData(auth::kUserId);
    auto res = GetPg().Execute(
        userver::storages::postgres::ClusterHostType::kMaster, real_medium::sql::kGetArticleIdBySlug, slug
    );
    if (res.IsEmpty()) {
        request.SetResponseStatus(userver::server::http::HttpStatus::kNotFound);
        return "null";
    }
    res = GetPg().Execute(
        userver::storages::postgres::ClusterHostType::kMaster, real_medium::sql::kDeleteArticleBySlug, slug, user_id
    );

    if (res.IsEmpty()) {
        request.SetResponseStatus(userver::server::http::HttpStatus::kForbidden);
        return "null";
    }

    return "null";
}

}  // namespace real_medium::handlers::articles_slug::del
