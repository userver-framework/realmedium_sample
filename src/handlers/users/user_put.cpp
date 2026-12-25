#include "user_put.hpp"
#include <docs/api/api.hpp>
#include <userver/crypto/hash.hpp>
#include "auth/request_context.hpp"
#include "db/sql.hpp"
#include "handlers/parse_request.hpp"
#include "models/user.hpp"
#include "utils/random.hpp"

namespace real_medium::handlers::users::put {

userver::formats::json::Value Handler::HandleRequestJsonThrow(
    const userver::server::http::HttpRequest&,
    const userver::formats::json::Value& request_json,
    userver::server::request::RequestContext& context
) const {
    auto user_id = context.GetData(auth::kUserId);

    const auto user_change_data = ParseRequest<UserUpdateDTO>(request_json["user"]);

    std::optional<std::string> password_hash = std::nullopt;
    std::optional<std::string> salt = std::nullopt;
    if (user_change_data.password) {
        salt = utils::random::GenerateSalt();
        password_hash = userver::crypto::hash::Sha256(user_change_data.password.value() + salt.value());
    }

    const auto result = GetPg().Execute(
        userver::storages::postgres::ClusterHostType::kMaster,
        sql::kUpdateUser,
        user_id,
        user_change_data.username,
        user_change_data.email,
        user_change_data.bio,
        user_change_data.image,
        password_hash,
        salt
    );

    auto user_result_data = result.AsSingleRow<real_medium::models::User>(userver::storages::postgres::kRowTag);

    return MakeUserResponseWithToken(user_result_data);
}

}  // namespace real_medium::handlers::users::put
