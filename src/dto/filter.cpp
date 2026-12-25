#include "filter.hpp"

#include <algorithm>
#include <cstdint>
#include <optional>
#include <string>
#include <string_view>

#include <userver/server/http/http_request.hpp>
#include <userver/utils/from_string.hpp>

#include <docs/api/api.hpp>

#include "utils/errors.hpp"

namespace real_medium::dto {
namespace {

std::optional<std::string> GetOptionalArg(const userver::server::http::HttpRequest& request, std::string_view name) {
    if (!request.HasArg(name)) {
        return std::nullopt;
    }

    return request.GetArg(name);
}

std::int32_t
GetPaginationArg(const userver::server::http::HttpRequest& request, std::string_view name, std::int32_t default_value) {
    if (!request.HasArg(name)) {
        return default_value;
    }

    const auto value = userver::utils::FromStringNoThrow<std::int32_t>(request.GetArg(name));
    if (!value) {
        throw utils::error::ValidationException("filters", "invalid filters entered");
    }
    return std::max<std::int32_t>(0, *value);
}

}  // namespace

handlers::ArticleFilterDTO ParseArticleFilter(const userver::server::http::HttpRequest& request) {
    handlers::ArticleFilterDTO filter;
    filter.tag = GetOptionalArg(request, "tag");
    filter.author = GetOptionalArg(request, "author");
    filter.favorited = GetOptionalArg(request, "favorited");
    filter.limit = GetPaginationArg(request, "limit", filter.limit);
    filter.offset = GetPaginationArg(request, "offset", filter.offset);
    return filter;
}

handlers::FeedArticleFilterDTO ParseFeedFilter(const userver::server::http::HttpRequest& request) {
    handlers::FeedArticleFilterDTO filter;
    filter.limit = GetPaginationArg(request, "limit", filter.limit);
    filter.offset = GetPaginationArg(request, "offset", filter.offset);
    return filter;
}

}  // namespace real_medium::dto
