#include "articles_slug_get.hpp"
#include "auth/request_context.hpp"
#include "db/sql.hpp"
#include "dto/article.hpp"
#include "models/article.hpp"

namespace real_medium::handlers::articles_slug::get {

std::string Handler::HandleApiRequest(
    const userver::server::http::HttpRequest& request,
    userver::server::request::RequestContext& context
) const {
    const auto& slug = request.GetPathArg("slug");
    const std::optional<std::string> userId = context.GetData(auth::kUserId);
    auto data = GetArticlesCache().Get();
    auto article = data->findArticleBySlug(slug);
    if (article == nullptr) {
        request.SetResponseStatus(userver::server::http::HttpStatus::kNotFound);
        return "null";
    }
    return ToJsonString(SingleArticleResponse{.article = real_medium::dto::ToArticle(*article, userId)});
}

}  // namespace real_medium::handlers::articles_slug::get
