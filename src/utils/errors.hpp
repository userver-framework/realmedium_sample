#pragma once
#include <userver/formats/json/value_builder.hpp>
#include <userver/server/handlers/exceptions.hpp>
#include "make_error.hpp"

namespace real_medium::utils::error {

class SlugifyException
    : public userver::server::handlers::ExceptionWithCode<userver::server::handlers::HandlerErrorCode::kClientError> {
public:
    using BaseType::BaseType;
};

}  // namespace real_medium::utils::error
