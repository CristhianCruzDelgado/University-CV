cmake_minimum_required(VERSION 3.10)
project(AuthSystemProject)

set(CMAKE_CXX_STANDARD 17)

# Include headers
include_directories(src)

# Find OpenSSL
find_package(OpenSSL REQUIRED)

# Find CppUnit (manually)
find_path(CPPUNIT_INCLUDE_DIR cppunit/TestCase.h)
find_library(CPPUNIT_LIBRARY cppunit)

# Main source files
set(SOURCES
    src/authManager.cc
    src/document.cc
    src/documentManager.cc
    src/message.cc
    src/messageManager.cc
    src/project.cc
    src/projectManager.cc
    src/user.cc
)

# Main executable (system)
add_executable(system src/main.cc ${SOURCES})
target_link_libraries(system OpenSSL::Crypto)

# ---- Tests ----
if (CPPUNIT_INCLUDE_DIR AND CPPUNIT_LIBRARY)
    message(STATUS "CppUnit found")
    include_directories(${CPPUNIT_INCLUDE_DIR})

    set(TEST_SOURCES
        tests/test_authManager.cpp
    )

    add_executable(runTests ${TEST_SOURCES} ${SOURCES})

    # Link CppUnit and OpenSSL manually
    target_link_libraries(runTests
        ${CPPUNIT_LIBRARY}
        OpenSSL::Crypto
    )
else()
    message(WARNING "CppUnit not found, the tests will not be built")
endif()
