#pragma once
#include <string>

struct IEmailService {
    virtual ~IEmailService() = default;
    virtual void sendWelcomeEmail(const std::string& to, const std::string& name) = 0;
};
