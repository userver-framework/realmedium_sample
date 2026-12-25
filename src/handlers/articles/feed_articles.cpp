#include "feed_articles.hpp"
#include <docs/api/api.hpp>
#include <sstream>
#include "auth/request_context.hpp"
#include "db/sql.hpp"
#include "dto/article.hpp"
#include "dto/filter.hpp"
#include "models/article.hpp"
#include "utils/errors.hpp"

namespace real_medium::handlers::articles::feed::get {

std::string Handler::HandleApiRequest(
    const userver::server::http::HttpRequest& request,
    userver::server::request::RequestContext& context
) const {
    handlers::FeedArticleFilterDTO filter;

    try {
        filter = dto::Parse<handlers::FeedArticleFilterDTO>(request);
    } catch (std::bad_cast& ex) {
        auto& response = request.GetHttpResponse();
        response.SetStatus(userver::server::http::HttpStatus::kUnprocessableEntity);
        return utils::error::MakeError("filters", "invalid filters entered");
    }

    auto user_id = context.GetData(auth::kUserId);
    auto data = GetArticlesCache().Get();
    auto articles = data->getFeed(filter, user_id.value());
    return ToJsonString(dto::ToArticlesResponse(articles, user_id));
}

}  // namespace real_medium::handlers::articles::feed::get
