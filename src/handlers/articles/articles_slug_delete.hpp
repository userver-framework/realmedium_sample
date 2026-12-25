#pragma once

#include <fmt/format.h>
#include <string_view>

#include <userver/storages/postgres/cluster.hpp>
#include <userver/storages/postgres/component.hpp>

#include "handlers/common.hpp"

namespace real_medium::handlers::articles_slug::del {

class Handler final : public Common {
public:
    static constexpr std::string_view kName{"handler-delete-article"};

    using Common::Common;

    std::string HandleApiRequest(
        const userver::server::http::HttpRequest& request,
        userver::server::request::RequestContext& context
    ) const override;
};

}  // namespace real_medium::handlers::articles_slug::del
