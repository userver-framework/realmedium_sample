#pragma once

#include <string_view>

#include "handlers/common.hpp"

namespace real_medium::handlers::tags::get {

class Handler final : public Common {
public:
    static constexpr std::string_view kName = "handler-get-tags";

    using Common::Common;

    std::string HandleApiRequest(
        const userver::server::http::HttpRequest&,
        userver::server::request::RequestContext&
    ) const override;
};

}  // namespace real_medium::handlers::tags::get
