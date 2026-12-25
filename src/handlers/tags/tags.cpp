#include "tags.hpp"

#include <string>
#include <vector>

#include <docs/api/api.hpp>
#include <userver/components/component.hpp>
#include <userver/storages/postgres/cluster.hpp>
#include <userver/storages/postgres/component.hpp>

namespace real_medium::handlers::tags::get {

std::string
Handler::HandleApiRequest(const userver::server::http::HttpRequest&, userver::server::request::RequestContext&) const {
    constexpr static auto kQuery = "SELECT tag_name FROM real_medium.tag_list";
    auto result = GetPg().Execute(userver::storages::postgres::ClusterHostType::kSlave, kQuery);
    return ToJsonString(TagsResponse{.tags = result.AsContainer<std::vector<std::string>>()});
}

}  // namespace real_medium::handlers::tags::get
