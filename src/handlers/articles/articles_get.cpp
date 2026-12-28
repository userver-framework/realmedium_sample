#include "articles_get.hpp"

#include "auth/request_context.hpp"
#include "dto/article.hpp"
#include "dto/filter.hpp"

namespace real_medium::handlers::articles::get {

std::string Handler::HandleApiRequest(
    const userver::server::http::HttpRequest& request,
    userver::server::request::RequestContext& context
) const {
    auto filter = dto::ParseArticleFilter(request);
    auto user_id = context.GetData(auth::kUserId);
    auto data = GetArticlesCache().Get();
    auto recent_articles = data->getRecent(filter);
    return ToJsonString(dto::ToArticlesResponse(recent_articles, user_id));
}

}  // namespace real_medium::handlers::articles::get
