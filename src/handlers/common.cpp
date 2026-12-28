#include "common.hpp"

#include <userver/components/component_config.hpp>
#include <userver/components/component_context.hpp>
#include <userver/formats/json/parser/exception.hpp>
#include <userver/http/content_type.hpp>
#include <userver/server/handlers/exceptions.hpp>
#include <userver/server/handlers/json_error_builder.hpp>
#include <userver/server/handlers/legacy_json_error_builder.hpp>
#include <userver/storages/postgres/component.hpp>

#include "utils/errors.hpp"

namespace real_medium::handlers {

Common::Common(
    const userver::components::ComponentConfig& config,
    const userver::components::ComponentContext& component_context
)
    : HttpHandlerBase(config, component_context),
      pg_cluster_(component_context.FindComponent<userver::components::Postgres>("realmedium-database").GetCluster()),
      articles_cache_(component_context.FindComponent<real_medium::cache::articles_cache::ArticlesCache>()) {}

std::string Common::HandleRequestThrow(
    const userver::server::http::HttpRequest& request,
    userver::server::request::RequestContext& context
) const {
    request.GetHttpResponse().SetContentType(userver::http::content_type::kApplicationJson);
    try {
        return HandleApiRequest(request, context);
    } catch (const userver::formats::json::parser::ParseError&) {
        // SAX diagnostics can include request data.
        using userver::server::handlers::ExternalBody;
        using userver::server::handlers::RequestParseError;
        throw RequestParseError(ExternalBody{"Invalid JSON body"});
    } catch (const utils::error::ValidationException& error) {
        request.SetResponseStatus(userver::server::http::HttpStatus::kUnprocessableEntity);
        return error.GetResponseBody();
    }
}

userver::server::handlers::FormattedErrorData Common::GetFormattedExternalErrorBody(
    const userver::server::handlers::CustomHandlerException& exception
) const {
    using userver::server::handlers::JsonErrorBuilder;
    using userver::server::handlers::LegacyJsonErrorBuilder;

    if (exception.GetServiceCode().empty()) {
        return {LegacyJsonErrorBuilder(exception).GetExternalBody(), LegacyJsonErrorBuilder::GetContentType()};
    }
    return {JsonErrorBuilder(exception).GetExternalBody(), JsonErrorBuilder::GetContentType()};
}

}  // namespace real_medium::handlers
