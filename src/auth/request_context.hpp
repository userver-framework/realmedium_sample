#pragma once

#include <optional>
#include <string>

#include <userver/server/request/storage_context.hpp>
#include <userver/utils/any_storage.hpp>

namespace real_medium::auth {

using StorageContext = userver::server::request::StorageContext;

/// User ID from authentication, or std::nullopt for an allowed anonymous request.
inline const userver::utils::AnyStorageDataTag<StorageContext, std::optional<std::string>> kUserId;

}  // namespace real_medium::auth
