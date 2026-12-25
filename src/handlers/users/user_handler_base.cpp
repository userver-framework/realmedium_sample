#include "user_handler_base.hpp"

#include <userver/components/component_context.hpp>

#include "auth/jwt.hpp"
#include "dto/user.hpp"
#include "models/user.hpp"

namespace real_medium::handlers {

UserHandlerBase::UserHandlerBase(
    const userver::components::ComponentConfig& config,
    const userver::components::ComponentContext& context
)
    : Common(config, context), jwt_(context.FindComponent<auth::Jwt>()) {}

std::string UserHandlerBase::MakeUserResponseWithToken(const models::User& user) const {
    return ToJsonString(UserResponse{.user = dto::ToUser(user, jwt_.MakeToken(user.id))});
}

}  // namespace real_medium::handlers
