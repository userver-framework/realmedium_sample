#pragma once

#include <string_view>

#include <userver/storages/postgres/cluster.hpp>

#include "handlers/users/user_handler_base.hpp"

namespace real_medium::handlers::users::post {

class RegisterUser final : public UserHandlerBase {
public:
    static constexpr std::string_view kName = "handler-register-user";
    using UserHandlerBase::UserHandlerBase;
    std::string HandleApiRequest(
        const userver::server::http::HttpRequest& request,
        userver::server::request::RequestContext& context
    ) const override;
};

}  // namespace real_medium::handlers::users::post
