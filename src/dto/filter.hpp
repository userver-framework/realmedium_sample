#pragma once

#include <userver/server/http/http_request.hpp>

#include <docs/api/api_fwd.hpp>

namespace real_medium::dto {

handlers::ArticleFilterDTO ParseArticleFilter(const userver::server::http::HttpRequest& request);

handlers::FeedArticleFilterDTO ParseFeedFilter(const userver::server::http::HttpRequest& request);

}  // namespace real_medium::dto
