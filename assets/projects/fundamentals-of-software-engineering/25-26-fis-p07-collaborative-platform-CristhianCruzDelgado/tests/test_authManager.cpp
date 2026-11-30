#include <cppunit/extensions/HelperMacros.h>
#include <cppunit/ui/text/TestRunner.h>
#include "authManager.h"
#include "iostream"

class AuthManagerTest : public CppUnit::TestFixture {
    CPPUNIT_TEST_SUITE(AuthManagerTest);
    CPPUNIT_TEST(testSuccessfulRegister);
    CPPUNIT_TEST(testFailedRegister);
    CPPUNIT_TEST(testSuccessfulLogin);
    CPPUNIT_TEST(testFailedLogin);
    CPPUNIT_TEST_SUITE_END();

private:
    AuthManager auth;

public:
    void setUp() override {
        // Runs before each test
        auth.registerUser("admin", "password");
    }

    void testSuccessfulRegister() {
        std::cout << "AuthManager Test1:\n";
        CPPUNIT_ASSERT(auth.registerUser("newuser", "newpassword"));
        std::cout << "\n";
    }

    void testFailedRegister() {
        // Registering the same user again must fail
        std::cout << "AuthManager Test2:\n";
        CPPUNIT_ASSERT(!auth.registerUser("admin", "password"));
        std::cout << "\n";
    }

    void testSuccessfulLogin() {
        std::cout << "AuthManager Test3:\n";
        CPPUNIT_ASSERT(auth.loginUser("admin", "password"));
        std::cout << "\n";
    }

    void testFailedLogin() {
        std::cout << "AuthManager Test4:\n";
        CPPUNIT_ASSERT(!auth.loginUser("admin", "wrongpassword"));
        std::cout << "\n";
    }
};

// Register the test class
CPPUNIT_TEST_SUITE_REGISTRATION(AuthManagerTest);

// --- Main that runs the tests ---
int main() {
    CppUnit::TextUi::TestRunner runner;
    runner.addTest(CppUnit::TestFactoryRegistry::getRegistry().makeTest());
    return runner.run() ? 0 : 1;
}
