#pragma once
#include <stdexcept>
#include <string>
#include "IUserRepository.hpp"
#include "IEmailService.hpp"

class UserService {
public:
    UserService(IUserRepository& repo, IEmailService& email)
        : repo_(repo), email_(email) {}

    User registerUser(const std::string& emailAddress, const std::string& name) {
        if (emailAddress.find('@') == std::string::npos) {
            throw std::invalid_argument("Email inválido");
        }
        if (repo_.existsByEmail(emailAddress)) {
            throw std::runtime_error("Ya existe");
        }
        User saved = repo_.save(User{emailAddress, name});
        email_.sendWelcomeEmail(saved.email, saved.name);
        return saved;
    }

private:
    IUserRepository& repo_;
    IEmailService& email_;
};
