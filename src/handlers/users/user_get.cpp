#include "user_get.hpp"
#include "auth/request_context.hpp"
#include "db/sql.hpp"
#include "models/user.hpp"
#include "utils/make_error.hpp"

namespace real_medium::handlers::users::get {

userver::formats::json::Value Handler::HandleRequestJsonThrow(
    const userver::server::http::HttpRequest& request,
    const userver::formats::json::Value& /*request_json*/,
    userver::server::request::RequestContext& context
) const {
    auto user_id = context.GetData(auth::kUserId);

    const auto result =
        GetPg().Execute(userver::storages::postgres::ClusterHostType::kMaster, sql::kFindUserById, user_id);

    if (result.IsEmpty()) {
        auto& response = request.GetHttpResponse();
        response.SetStatus(userver::server::http::HttpStatus::kNotFound);
        return utils::error::MakeError("user_id", "Invalid user_id. Not found.");
    }

    auto user = result.AsSingleRow<real_medium::models::User>(userver::storages::postgres::kRowTag);

    return MakeUserResponseWithToken(user);
}

}  // namespace real_medium::handlers::users::get
