#include "comments_get.hpp"

#include <userver/components/component_config.hpp>
#include <userver/components/component_context.hpp>
#include <userver/storages/postgres/cluster.hpp>

#include "auth/request_context.hpp"
#include "db/sql.hpp"
#include "dto/comment.hpp"
#include "utils/errors.hpp"

namespace real_medium::handlers::comments::get {

Handler::Handler(
    const userver::components::ComponentConfig& config,
    const userver::components::ComponentContext& component_context
)
    : Common(config, component_context),
      comments_cache_(component_context.FindComponent<real_medium::cache::comments_cache::CommentsCache>()) {}

std::string Handler::HandleApiRequest(
    const userver::server::http::HttpRequest& request,
    userver::server::request::RequestContext& context
) const {
    auto user_id = context.GetData(auth::kUserId);
    const auto& slug = request.GetPathArg("slug");
    const auto articles_data = GetArticlesCache().Get();
    if (!articles_data->findArticleBySlug(slug)) {
        auto& response = request.GetHttpResponse();
        response.SetStatus(userver::server::http::HttpStatus::kNotFound);
        return utils::error::MakeError("slug", "Invalid slug");
    }
    const auto comments_data = comments_cache_.Get();
    const auto res_find_comments = comments_data->findComments(slug);

    MultipleCommentsResponse response;
    response.comments.reserve(res_find_comments.size());
    for (const auto& [id, comment] : res_find_comments) {
        response.comments.push_back(dto::ToComment(*comment, user_id));
    }
    return ToJsonString(response);
}

}  // namespace real_medium::handlers::comments::get
