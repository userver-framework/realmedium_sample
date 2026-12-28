#include <string>
#include <string_view>

#include <fmt/format.h>
#include <gtest/gtest.h>

#include <docs/api/api.hpp>
#include <userver/formats/json/parser/exception.hpp>
#include <userver/formats/parse/to.hpp>

namespace real_medium::handlers {
namespace {

template <typename Request>
void ExpectParseErrorAt(std::string_view json, std::string_view path) {
    try {
        FromJsonString(json, userver::formats::parse::To<Request>{});
        ADD_FAILURE() << "Expected ParseError at " << path;
    } catch (const userver::formats::json::parser::ParseError& error) {
        EXPECT_EQ(error.GetPath(), path);
    }
}

TEST(RequestValidation, LoginRequiresCredentials) {
    ExpectParseErrorAt<LoginUserRequest>(R"({"user":{"password":"secret"}})", "user.email");
    ExpectParseErrorAt<LoginUserRequest>(R"({"user":{"email":"valid@example.com"}})", "user.password");
}

TEST(RequestValidation, LoginRequiresValidEmail) {
    ExpectParseErrorAt<LoginUserRequest>(R"({"user":{"email":"invalid","password":"secret"}})", "user.email");
    ExpectParseErrorAt<LoginUserRequest>(R"({"user":{"email":42,"password":"secret"}})", "user.email");
}

TEST(RequestValidation, LoginRequiresNonemptyPassword) {
    ExpectParseErrorAt<LoginUserRequest>(R"({"user":{"email":"valid@example.com","password":""}})", "user.password");
}

TEST(RequestValidation, RegistrationRequiresCredentials) {
    ExpectParseErrorAt<NewUserRequest>(
        R"({"user":{"email":"valid@example.com","password":"secret"}})", "user.username"
    );
    ExpectParseErrorAt<NewUserRequest>(R"({"user":{"username":"valid","password":"secret"}})", "user.email");
    ExpectParseErrorAt<NewUserRequest>(R"({"user":{"username":"valid","email":"valid@example.com"}})", "user.password");
}

TEST(RequestValidation, RegistrationRequiresValidEmail) {
    ExpectParseErrorAt<NewUserRequest>(
        R"({"user":{"username":"valid","email":"invalid","password":"secret"}})", "user.email"
    );
}

TEST(RequestValidation, RegistrationRequiresNonemptyUsernameAndPassword) {
    ExpectParseErrorAt<NewUserRequest>(
        R"({"user":{"username":"","email":"valid@example.com","password":"secret"}})", "user.username"
    );
    ExpectParseErrorAt<NewUserRequest>(
        R"({"user":{"username":"valid","email":"valid@example.com","password":""}})", "user.password"
    );
}

TEST(RequestValidation, UserUpdateRequiresValidEmailWhenProvided) {
    ExpectParseErrorAt<UpdateUserRequest>(R"({"user":{"email":"invalid"}})", "user.email");
}

TEST(RequestValidation, UserUpdateRequiresNonemptyUsernameAndPasswordWhenProvided) {
    ExpectParseErrorAt<UpdateUserRequest>(R"({"user":{"username":""}})", "user.username");
    ExpectParseErrorAt<UpdateUserRequest>(R"({"user":{"password":""}})", "user.password");
}

TEST(RequestValidation, NewArticleRequiresTitleDescriptionAndBody) {
    ExpectParseErrorAt<NewArticleRequest>(
        R"({"article":{"description":"Valid description","body":"Valid body"}})", "article.title"
    );
    ExpectParseErrorAt<NewArticleRequest>(
        R"({"article":{"title":"Valid title","body":"Valid body"}})", "article.description"
    );
    ExpectParseErrorAt<NewArticleRequest>(
        R"({"article":{"title":"Valid title","description":"Valid description"}})", "article.body"
    );
}

std::string ArticleJson(std::string_view title, std::string_view description, std::string_view body) {
    return fmt::format(R"({{"article":{{"title":"{}","description":"{}","body":"{}"}}}})", title, description, body);
}

template <typename Request>
class ArticleRequestValidation : public ::testing::Test {};

using ArticleRequests = ::testing::Types<NewArticleRequest, UpdateArticleRequestBody>;
TYPED_TEST_SUITE(ArticleRequestValidation, ArticleRequests);

TYPED_TEST(ArticleRequestValidation, RejectsTitleOutsideLengthRange) {
    ExpectParseErrorAt<TypeParam>(ArticleJson("at", "Valid description", "Valid body"), "article.title");
    ExpectParseErrorAt<TypeParam>(
        ArticleJson(std::string(257, 'a'), "Valid description", "Valid body"), "article.title"
    );
}

TYPED_TEST(ArticleRequestValidation, RejectsDescriptionOutsideLengthRange) {
    ExpectParseErrorAt<TypeParam>(ArticleJson("Valid title", "four", "Valid body"), "article.description");
    ExpectParseErrorAt<TypeParam>(
        ArticleJson("Valid title", std::string(8193, 'a'), "Valid body"), "article.description"
    );
}

TYPED_TEST(ArticleRequestValidation, RejectsBodyOutsideLengthRange) {
    ExpectParseErrorAt<TypeParam>(ArticleJson("Valid title", "Valid description", "four"), "article.body");
    ExpectParseErrorAt<TypeParam>(
        ArticleJson("Valid title", "Valid description", std::string(65536, 'a')), "article.body"
    );
}

TEST(RequestValidation, NewArticleRejectsTagOutsideLengthRange) {
    constexpr std::string_view kArticleWithTag =
        R"({{"article":{{"title":"Valid title","description":"Valid description","body":"Valid body","tags":["valid","{}"]}}}})";
    ExpectParseErrorAt<NewArticleRequest>(fmt::format(kArticleWithTag, "я"), "article.tags.[1]");
    ExpectParseErrorAt<NewArticleRequest>(fmt::format(kArticleWithTag, std::string(257, 'a')), "article.tags.[1]");
}

TEST(RequestValidation, NewCommentRequiresNonemptyBody) {
    ExpectParseErrorAt<NewCommentRequest>(R"({"comment":{}})", "comment.body");
    ExpectParseErrorAt<NewCommentRequest>(R"({"comment":{"body":""}})", "comment.body");
}

}  // namespace
}  // namespace real_medium::handlers
