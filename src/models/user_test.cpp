#include "user.hpp"

#include <gtest/gtest.h>

#include <userver/formats/json/serialize.hpp>

#include "dto/user.hpp"

namespace real_medium::models {

TEST(User, SerializesPublicFieldsAndSuppliedToken) {
    User user{};
    user.id = "user-1";
    user.bio = "Quotes: \" and backslash: \\";
    const auto json = userver::formats::json::FromString(
        handlers::ToJsonString(handlers::UserResponse{.user = dto::ToUser(user, "issued-token")})
    )["user"];

    EXPECT_EQ(json["bio"].As<std::string>(), user.bio);
    EXPECT_TRUE(json.HasMember("image"));
    EXPECT_TRUE(json["image"].IsNull());
    EXPECT_EQ(json["token"].As<std::string>(), "issued-token");
    EXPECT_FALSE(json.HasMember("id"));
    EXPECT_FALSE(json.HasMember("password_hash"));
    EXPECT_FALSE(json.HasMember("salt"));
}

}  // namespace real_medium::models
