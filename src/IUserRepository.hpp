#pragma once
#include <string>
#include "User.hpp"

struct IUserRepository {
    virtual ~IUserRepository() = default;
    virtual bool existsByEmail(const std::string& email) = 0;
    virtual User save(const User& user) = 0;
};
