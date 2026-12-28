#include "feed_articles.hpp"

#include "auth/request_context.hpp"
#include "dto/article.hpp"
#include "dto/filter.hpp"

namespace real_medium::handlers::articles::feed::get {

std::string Handler::HandleApiRequest(
    const userver::server::http::HttpRequest& request,
    userver::server::request::RequestContext& context
) const {
    auto filter = dto::ParseFeedFilter(request);
    auto user_id = context.GetData(auth::kUserId);
    auto data = GetArticlesCache().Get();
    auto articles = data->getFeed(filter, user_id.value());
    return ToJsonString(dto::ToArticlesResponse(articles, user_id));
}

}  // namespace real_medium::handlers::articles::feed::get
