#include "users.hpp"

#include <string>

#include <docs/api/api.hpp>
#include <userver/crypto/hash.hpp>

#include "db/sql.hpp"
#include "models/user.hpp"
#include "utils/errors.hpp"
#include "utils/random.hpp"
#include "validators/validators.hpp"

namespace real_medium::handlers::users::post {

std::string RegisterUser::
    HandleApiRequest(const userver::server::http::HttpRequest& request, userver::server::request::RequestContext&)
        const {
    const auto user_register =
        FromJsonString(request.RequestBody(), userver::formats::parse::To<NewUserRequest>{}).user;

    try {
        validator::validate(user_register);
    } catch (const utils::error::ValidationException& err) {
        request.SetResponseStatus(userver::server::http::HttpStatus::kUnprocessableEntity);
        return err.GetResponseBody();
    }

    auto salt = utils::random::GenerateSalt();
    auto hash_password = userver::crypto::hash::Sha256(user_register.password.value() + salt);
    models::User result_user;
    try {
        auto query_result = GetPg().Execute(
            userver::storages::postgres::ClusterHostType::kMaster,
            sql::kInsertUser,
            user_register.username,
            user_register.email,
            user_register.bio,
            user_register.image,
            hash_password,
            salt
        );
        result_user = query_result.AsSingleRow<models::User>(userver::storages::postgres::kRowTag);
    } catch (const userver::storages::postgres::UniqueViolation& ex) {
        auto& response = request.GetHttpResponse();
        response.SetStatus(userver::server::http::HttpStatus::kUnprocessableEntity);
        return utils::error::MakeError(ex.GetServerMessage().GetConstraint(), ex.GetServerMessage().GetDetail());
    }

    return MakeUserResponseWithToken(result_user);
}

}  // namespace real_medium::handlers::users::post
