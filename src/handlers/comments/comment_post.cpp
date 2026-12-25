#include "comment_post.hpp"

#include <docs/api/api.hpp>

#include "auth/request_context.hpp"
#include "db/sql.hpp"
#include "dto/comment.hpp"
#include "models/comment.hpp"

#include "utils/errors.hpp"
#include "validators/validators.hpp"

namespace real_medium::handlers::comments::post {

std::string Handler::HandleApiRequest(
    const userver::server::http::HttpRequest& request,
    userver::server::request::RequestContext& context
) const {
    auto user_id = context.GetData(auth::kUserId);
    const auto comment_json =
        FromJsonString(request.RequestBody(), userver::formats::parse::To<NewCommentRequest>{}).comment;

    try {
        validator::validate(comment_json);
    } catch (const utils::error::ValidationException& err) {
        request.SetResponseStatus(userver::server::http::HttpStatus::kUnprocessableEntity);
        return err.GetResponseBody();
    }

    const auto& comment_body = comment_json.body;
    const auto& slug = request.GetPathArg("slug");

    const auto res_find_article =
        GetPg().Execute(userver::storages::postgres::ClusterHostType::kMaster, sql::kFindIdArticleBySlug, slug);

    if (res_find_article.IsEmpty()) {
        auto& response = request.GetHttpResponse();
        response.SetStatus(userver::server::http::HttpStatus::kNotFound);
        return utils::error::MakeError("article_id", "Invalid article_id.");
    }

    const auto article_id = res_find_article.AsSingleRow<std::string>();

    const auto res_ins_new_comment = GetPg().Execute(
        userver::storages::postgres::ClusterHostType::kMaster, sql::kAddComment, comment_body, user_id, article_id
    );

    if (res_ins_new_comment.IsEmpty()) {
        auto& response = request.GetHttpResponse();
        response.SetStatus(userver::server::http::HttpStatus::kNotImplemented);  // 501, мб надо
                                                                                 // заменить
        return utils::error::MakeError("none", "Unknown error. The comment was not added to the database.");
    }

    return ToJsonString(
        SingleCommentResponse{
            .comment =
                dto::ToComment(res_ins_new_comment.AsSingleRow<models::Comment>(userver::storages::postgres::kRowTag)),
        }
    );
}

}  // namespace real_medium::handlers::comments::post
