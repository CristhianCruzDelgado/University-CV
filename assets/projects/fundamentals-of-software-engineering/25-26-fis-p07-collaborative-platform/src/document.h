#ifndef DOCUMENT_H
#define DOCUMENT_H

#include <string>

class Document {
private:
    std::string name;
    std::string owner;

public:
    Document(const std::string& name, const std::string& owner);

    std::string getName() const;
    std::string getOwner() const;


    void setName(const std::string& newName);
    void setOwner(const std::string& newOwner);

};

#endif // DOCUMENT_H