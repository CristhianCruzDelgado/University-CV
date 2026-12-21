#include "authManager.h"
#include "projectManager.h"
#include "messageManager.h"
#include <iostream>
#include <string>
#include <limits>
#include <unistd.h> // For sleep()

// ANSI color codes
#define RESET   "\033[0m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN    "\033[36m"
#define BOLD    "\033[1m"

void clearScreen() {
    std::cout << "\033[2J\033[1;1H"; // ANSI codes that clear the screen
}

void showHeader(const std::string& title) {
    clearScreen();
    std::cout << BOLD << BLUE << "========================================================\n";
    std::cout << "          " << title << "\n";
    std::cout << "========================================================\n" << RESET;
}

void showMainMenu() {
    showHeader("Project Management System");
    std::cout << GREEN << BOLD << "\nMain Menu:\n" << RESET;
    std::cout << "1. Sign up\n";
    std::cout << "2. Log in\n";
    std::cout << "3. Password recovery\n";
    std::cout << "4. Exit\n";
    std::cout << YELLOW << "\nSelect an option: " << RESET;
}

void showProjectMenu(const std::string& username) {
    showHeader("Project Management - User: " + username);
    std::cout << GREEN << BOLD << "\nProjects Menu:\n" << RESET;
    std::cout << "1. Create a new project\n";
    std::cout << "2. View my projects\n";
    std::cout << "3. Edit a project\n";
    std::cout << "4. Work on a project\n";
    std::cout << "5. Delete a project\n";
    std::cout << "6. Search projects by name\n";
    std::cout << "7. Mark a project as favorite\n";
    std::cout << "8. View favorite projects\n";
    std::cout << "9. Send a message\n";
    std::cout << "10. View my messages\n";
    std::cout << "11. Manage reminders\n";
    std::cout << "12. Notification preferences\n";
    std::cout << "13. Log out\n";
    std::cout << YELLOW << "\nSelect an option: " << RESET;
}

void showDocumentMenu() {
    std::cout << GREEN << BOLD << "\nDocuments Menu:\n" << RESET;
    std::cout << "1. Create a new document\n";
    std::cout << "2. View my documents\n";
    std::cout << "3. Edit a document\n";
    std::cout << "4. Delete a document\n";
    std::cout << "5. Back\n";
    std::cout << YELLOW << "\nSelect an option: " << RESET;
}

void showReminderMenu() {
    std::cout << GREEN << BOLD << "\nReminders Menu:\n" << RESET;
    std::cout << "1. Add a reminder\n";
    std::cout << "2. Delete a reminder\n";
    std::cout << "3. Back\n";
    std::cout << YELLOW << "\nSelect an option: " << RESET;
}

void pressEnterToContinue() {
    std::cout << YELLOW << "\nPress Enter to continue..." << RESET;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cin.get();
}

int getIntInput(const std::string& prompt, int min, int max) {
    int value;
    while (true) {
        std::cout << YELLOW << prompt << RESET;
        std::cin >> value;
        
        if (std::cin.fail() || value < min || value > max) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << RED << "Invalid input. Please enter a number between " 
                      << min << " and " << max << ".\n" << RESET;
        } else {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }
    }
}

std::string getStringInput(const std::string& prompt, bool required = true) {
    std::string value;
    while (true) {
        std::cout << YELLOW << prompt << RESET;
        std::getline(std::cin, value);
        
        if (!required || !value.empty()) {
            return value;
        }
        std::cout << RED << "This field is required. Please enter a value.\n" << RESET;
    }
}


int main() {
    AuthManager authManager;
    ProjectManager projectManager;
    DocumentManager documentManager;
    MessageManager messageManager;
    int option;
    std::string currentUser;
    
    do {
        if (currentUser.empty()) {
            showMainMenu();
            option = getIntInput("", 1, 4);
            
            switch(option) {
                case 1: {
                    showHeader("User Sign-up");
                    std::string username = getStringInput("Username: ");
                    std::string password = getStringInput("Password: ");
                    authManager.registerUser(username, password);
                    pressEnterToContinue();
                    break;
                }
                    
                case 2: {
                    showHeader("Log In");
                    std::string username = getStringInput("Username: ");
                    std::string password = getStringInput("Password: ");
                    if (authManager.loginUser(username, password)) {
                        currentUser = username;
                        std::cout << GREEN << "\nLogged in successfully!\n" << RESET;
                        sleep(1);
                    } else {
                        std::cout << RED << "\nInvalid credentials.\n" << RESET;
                        pressEnterToContinue();
                    }
                    break;
                }
                    
                case 3: {
                    showHeader("Password Recovery");
                    std::string username = getStringInput("Username: ");
                    authManager.requestPasswordReset(username);
                    pressEnterToContinue();
                    break;
                }
                    
                case 4:
                    std::cout << GREEN << "\nExiting the system...\n" << RESET;
                    break;
            }
        } else {
            showProjectMenu(currentUser);
            option = getIntInput("", 1, 13);
            
            switch(option) {
                case 1: {
                    showHeader("Create a New Project");
                    std::string name = getStringInput("Project name: ");
                    std::string startDate = getStringInput("Start date (YYYY-MM-DD): ");
                    std::string endDate = getStringInput("End date (YYYY-MM-DD): ");
                    std::string description = getStringInput("Description: ");
                    bool is_favorite = getIntInput("Favorite? (1: Yes, 0: No): ", 0, 1);
                    
                    Project newProject(name, startDate, endDate, description, currentUser, documentManager, is_favorite);
                    if (projectManager.createProject(newProject)) {
                        std::cout << GREEN << "\nProject created successfully!\n" << RESET;
                    } else {
                        std::cout << RED << "\nError: a project with that name already exists.\n" << RESET;
                    }
                    pressEnterToContinue();
                    break;
                }
                
                case 2: {
                    showHeader("My Projects");
                    projectManager.listUserProjects(currentUser);
                    pressEnterToContinue();
                    break;
                }
                
                case 3: {
                    showHeader("Edit a Project");
                    projectManager.listUserProjects(currentUser);
                    std::string projectName = getStringInput("\nName of the project to edit: ");
                    
                    Project existingProject = projectManager.getProject(currentUser, projectName);
                    if (existingProject.getName().empty()) {
                        std::cout << RED << "\nProject not found.\n" << RESET;
                        pressEnterToContinue();
                        break;
                    }
                    
                    existingProject.showProjectDetails();
                    
                    std::string newName = getStringInput("\nNew name (leave empty to keep it): ", false);
                    std::string newStartDate = getStringInput("New start date (leave empty to keep it): ", false);
                    std::string newEndDate = getStringInput("New end date (leave empty to keep it): ", false);
                    std::string newFavorite = getStringInput("Favorite? (1: Yes, 0: No, leave empty to keep it): ", false);
                    std::string newDescription = getStringInput("New description (leave empty to keep it): ", false);
                    
                    if (!newName.empty()) existingProject.setName(newName);
                    if (!newStartDate.empty()) existingProject.setStartDate(newStartDate);
                    if (!newEndDate.empty()) existingProject.setEndDate(newEndDate);
                    if (!newFavorite.empty()) existingProject.setFavorite(newFavorite == "1");
                    if (!newDescription.empty()) existingProject.setDescription(newDescription);
                    
                    if (projectManager.updateProject(existingProject)) {
                        std::cout << GREEN << "\nProject updated successfully!\n" << RESET;
                    } else {
                        std::cout << RED << "\nError updating the project.\n" << RESET;
                    }
                    pressEnterToContinue();
                    break;
                }
                
                case 4 : {
                    showHeader("Work on a Project");
                    projectManager.listUserProjects(currentUser);
                    std::string projectName = getStringInput("\nName of the project to work on: ");

                    Project existingProject = projectManager.getProject(currentUser, projectName);
                    if (existingProject.getName().empty()) {
                        std::cout << RED << "\nProject not found.\n" << RESET;
                        break;
                    }

                    showDocumentMenu();
                    int reminderOption = getIntInput("", 1, 5);

                    switch (reminderOption) {
                        case 1: {
                            showHeader("Create a New Document");
                            std::string name = getStringInput("\nDocument name: ");

                            Document newDocument(name, currentUser);
                            if (existingProject.getDocumentManager().createDocument(newDocument)) {
                                std::cout << GREEN << "\nDocument created successfully!\n" << RESET;
                            } else {
                                std::cout << RED << "\nError: a document with that name already exists.\n" << RESET;
                            }

                            break;
                        }

                        case 2: {
                            showHeader("My Documents");

                            existingProject.getDocumentManager().listUserDocuments(currentUser);

                            break;
                        }

                        case 3: {
                            showHeader("Edit a Document");

                            existingProject.getDocumentManager().listUserDocuments(currentUser);
                            std::string documentName = getStringInput("\nName of the document to edit: ");

                            Document existingDocument = existingProject.getDocumentManager().getDocument(currentUser, documentName);
                            if (existingDocument.getName().empty()) {
                                std::cout << RED << "\nDocument not found.\n" << RESET;
                                break;
                            }

                            // editing still to be implemented ...

                            break;
                        }

                        case 4: {
                            showHeader("Delete a Document");

                            existingProject.getDocumentManager().listUserDocuments(currentUser);
                            std::string documentName = getStringInput("\nName of the document to delete: ");

                            Document existingDocument = existingProject.getDocumentManager().getDocument(currentUser, documentName);
                            if (existingDocument.getName().empty()) {
                                std::cout << RED << "\nDocument not found.\n" << RESET;
                                break;
                            }

                            if (existingProject.getDocumentManager().deleteDocument(currentUser, documentName)) {
                                std::cout << GREEN << "\nDocument deleted successfully!\n" << RESET;
                            } else {
                                std::cout << RED << "\nError: document not found.\n" << RESET;
                            }

                            break;
                        }

                        default: {
                            break;
                        }
                    }

                    pressEnterToContinue();
                    break;
                }

                case 5: {
                    showHeader("Delete a Project");
                    projectManager.listUserProjects(currentUser);
                    std::string projectName = getStringInput("\nName of the project to delete: ");
                    
                    if (projectManager.deleteProject(currentUser, projectName)) {
                        std::cout << GREEN << "\nProject deleted successfully!\n" << RESET;
                    } else {
                        std::cout << RED << "\nError: project not found.\n" << RESET;
                    }
                    pressEnterToContinue();
                    break;
                }

                case 6: {
                    showHeader("Search Projects by Name");
                    std::string projectName = getStringInput("Name of the project to search for: ");
                    std::vector<Project> foundProjects = projectManager.searchProjectsByName(currentUser, projectName);
                    
                    if (foundProjects.empty()) {
                        std::cout << RED << "\nNo projects found with that name.\n" << RESET;
                    } else {
                        for (const auto& project : foundProjects) {
                            project.showProjectDetails();
                        }
                    }
                    pressEnterToContinue();
                    break;
                }

                case 7: {
                    showHeader("Mark a Project as Favorite");
                    projectManager.listUserProjects(currentUser);
                    std::string projectName = getStringInput("\nName of the project to mark as favorite: ");
                    
                    if (projectManager.toggleFavorite(currentUser, projectName)) {
                        std::cout << GREEN << "\nProject marked as favorite!\n" << RESET;
                    } else {
                        std::cout << RED << "\nError: project not found.\n" << RESET;
                    }
                    pressEnterToContinue();
                    break;
                }
                
                case 8: {
                    showHeader("Favorite Projects");
                    std::vector<Project> favoriteProjects = projectManager.getFavoriteProjects(currentUser);
                    if (favoriteProjects.empty()) {
                        std::cout << RED << "\nYou have no favorite projects.\n" << RESET;
                    } else {
                        for (const auto& project : favoriteProjects) {
                            std::cout << MAGENTA << "Name: " << project.getName() << RESET << "\n";
                            std::cout << "Description: " << project.getDescription() << "\n";
                            std::cout << "----------------------------------\n";
                        }
                    }
                    pressEnterToContinue();
                    break;
                }

                case 9: {
                    showHeader("Send a Message");
                    std::string recipient = getStringInput("\nRecipient user: ");
                    std::string content = getStringInput("\nMessage: ");
                    if (authManager.userExists(recipient)) {
                        std::string timestamp = messageManager.getCurrentTimestamp();  // Current timestamp
                        Message msg(currentUser, recipient, content, timestamp); 
                        messageManager.sendMessage(msg);
                        std::cout << GREEN << "\nMessage sent successfully!\n" << RESET;
                    } else {
                        std::cout << RED << "\nError: the user does not exist.\n" << RESET;
                    }
                    pressEnterToContinue();
                    break;
                }
                
                case 10: {
                    showHeader("My Messages");
                    std::vector<Message> messages = messageManager.getReceivedMessages(currentUser);
                    if (messages.empty()) {
                        std::cout << RED << "\nYou have no messages.\n" << RESET;
                    } else {
                        for (const auto& msg : messages) {
                            std::cout << MAGENTA << "From: " << msg.getSender() << RESET << "\n";
                            std::cout << "Message: " << msg.getContent() << "\n";
                            std::cout << "------------------------------\n";
                        }
                    }
                    pressEnterToContinue();
                    break;
                }
                
                case 11: {
                    showHeader("Reminder Management");
                    authManager.showReminders(currentUser);
                    showReminderMenu();

                    int reminderOption = getIntInput("", 1, 3);
                    
                    if (reminderOption == 1) {
                        std::string date = getStringInput("Date (YYYY-MM-DD): ");
                        std::string time = getStringInput("Time (HH:MM): ");
                        std::string message = getStringInput("Reminder message: ");
                        
                        // Show the projects the reminder can relate to (optional)
                        projectManager.listUserProjects(currentUser);
                        std::string project = getStringInput("Related project (leave empty if none): ", false);
                        
                        if (authManager.addReminder(currentUser, date, time, message, project)) {
                            std::cout << GREEN << "\nReminder added successfully!\n" << RESET;
                        } else {
                            std::cout << RED << "\nError adding the reminder.\n" << RESET;
                        }
                    } else if (reminderOption == 2) {
                        authManager.showReminders(currentUser);
                        int index = getIntInput("Number of the reminder to delete: ", 1, 100) - 1;
                        if (authManager.removeReminder(currentUser, index)) {
                            std::cout << GREEN << "\nReminder deleted successfully!\n" << RESET;
                        } else {
                            std::cout << RED << "\nError deleting the reminder.\n" << RESET;
                        }
                    }
                    pressEnterToContinue();
                    break;
                }
                
                case 12: {
                    showHeader("Notification Preferences");
                    authManager.showNotificationPrefs(currentUser);
                    
                    User* user = authManager.findUserByUsername(currentUser);
                    if (!user) {
                        std::cout << RED << "\nError: user not found.\n" << RESET;
                        pressEnterToContinue();
                        break;
                    }
                    
                    auto prefs = user->getNotificationPrefs();
                    
                    std::cout << "\nSelect which notifications to turn on or off: ";
                    int prefOption = getIntInput("", 1, 5);
                    if (prefOption >= 1 && prefOption <= 4) {
                        // Toggle the selected preference
                        switch(prefOption) {
                            case 1: prefs.email_notifications = !prefs.email_notifications; break;
                            case 2: prefs.app_notifications = !prefs.app_notifications; break;
                            case 3: prefs.project_updates = !prefs.project_updates; break;
                            case 4: prefs.message_notifications = !prefs.message_notifications; break;
                        }
                        
                        if (authManager.updateNotificationPrefs(currentUser, 
                                                              prefs.email_notifications,
                                                              prefs.app_notifications,
                                                              prefs.project_updates,
                                                              prefs.message_notifications)) {
                            std::cout << GREEN << "\nPreferences updated!\n" << RESET;
                        } else {
                            std::cout << RED << "\nError updating the preferences.\n" << RESET;
                        }
                    }
                    pressEnterToContinue();
                    break;
                }

                case 13:
                    currentUser.clear();
                    std::cout << GREEN << "\nLogged out successfully.\n" << RESET;
                    sleep(1);
                    break;
            }
        }
    } while(option != 4 || !currentUser.empty());
    
    return 0;
}