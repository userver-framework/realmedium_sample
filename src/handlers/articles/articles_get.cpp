#include "articles_get.hpp"
#include <docs/api/api.hpp>
#include "auth/request_context.hpp"
#include "db/sql.hpp"
#include "dto/article.hpp"
#include "dto/filter.hpp"
#include "models/article.hpp"
#include "utils/errors.hpp"

namespace real_medium::handlers::articles::get {

std::string Handler::HandleApiRequest(
    const userver::server::http::HttpRequest& request,
    userver::server::request::RequestContext& context
) const {
    handlers::ArticleFilterDTO filter;

    try {
        filter = dto::Parse<handlers::ArticleFilterDTO>(request);
    } catch (std::bad_cast& ex) {
        auto& response = request.GetHttpResponse();
        response.SetStatus(userver::server::http::HttpStatus::kUnprocessableEntity);
        return utils::error::MakeError("filters", "invalid filters entered");
    }

    auto user_id = context.GetData(auth::kUserId);
    auto data = GetArticlesCache().Get();
    auto recent_articles = data->getRecent(filter);
    return ToJsonString(dto::ToArticlesResponse(recent_articles, user_id));
}

}  // namespace real_medium::handlers::articles::get
