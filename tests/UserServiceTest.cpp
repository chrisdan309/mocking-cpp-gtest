#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include "UserService.hpp"
#include "IUserRepository.hpp"
#include "IEmailService.hpp"

using ::testing::_;
using ::testing::Return;
using ::testing::DoAll;
using ::testing::Invoke;
using ::testing::Exactly;

struct MockUserRepository : public IUserRepository {
    MOCK_METHOD(bool, existsByEmail, (const std::string&), (override));
    MOCK_METHOD(User, save, (const User&), (override));
};

struct MockEmailService : public IEmailService {
    MOCK_METHOD(void, sendWelcomeEmail, (const std::string&, const std::string&), (override));
};

TEST(UserServiceTest, RegistraYEnviaCorreoCuandoNoExiste) {
    MockUserRepository repo;
    MockEmailService email;
    UserService service(repo, email);

    EXPECT_CALL(repo, existsByEmail("ana@acme.com"))
        .Times(Exactly(1))
        .WillOnce(Return(false));

    EXPECT_CALL(repo, save(_))
        .Times(Exactly(1))
        .WillOnce(Invoke([](const User& u){ return u; })); // devuelve el mismo user

    EXPECT_CALL(email, sendWelcomeEmail("ana@acme.com", "Ana"))
        .Times(Exactly(1));

    User result = service.registerUser("ana@acme.com", "Ana");
    EXPECT_EQ(result.email, "ana@acme.com");
    EXPECT_EQ(result.name, "Ana");
}

TEST(UserServiceTest, LanzaSiEmailInvalidoYNoLlamaDependencias) {
    MockUserRepository repo;
    MockEmailService email;
    UserService service(repo, email);

    // No se esperan llamadas a repo/email:
    EXPECT_THROW(service.registerUser("sin-arroba", "Ana"), std::invalid_argument);
    // gMock verificará que no hubo EXPECT_CALL incumplidas
}

TEST(UserServiceTest, LanzaSiUsuarioExisteYNoEnviaEmail) {
    MockUserRepository repo;
    MockEmailService email;
    UserService service(repo, email);

    EXPECT_CALL(repo, existsByEmail("ana@acme.com"))
        .Times(Exactly(1))
        .WillOnce(Return(true));

    // No debería intentar guardar ni enviar email:
    EXPECT_CALL(repo, save).Times(0);
    EXPECT_CALL(email, sendWelcomeEmail).Times(0);

    EXPECT_THROW(service.registerUser("ana@acme.com", "Ana"), std::runtime_error);
}
