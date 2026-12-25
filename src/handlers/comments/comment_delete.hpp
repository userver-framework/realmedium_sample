#pragma once

#include <string_view>

#include "handlers/common.hpp"

namespace real_medium::handlers::comments::del {

class Handler final : public Common {
public:
    static constexpr std::string_view kName = "handler-comment-delete";

    using Common::Common;

    std::string HandleApiRequest(
        const userver::server::http::HttpRequest& request,
        userver::server::request::RequestContext& context
    ) const override;
};

}  // namespace real_medium::handlers::comments::del
