#ifndef DOCUMENTMANAGER_H
#define DOCUMENTMANAGER_H

#include <vector>
#include <string>

#include "document.h"

class DocumentManager {
private:
  std::string documentsFile = "../data/documents.json";

  void loadDocuments();
  void saveDocuments();

  std::vector<Document> documents;

public:
  DocumentManager();

  bool createDocument(const Document& document);
  bool updateDocument(const Document& document);
  bool deleteDocument(const std::string& owner, const std::string& documentName);
  void listUserDocuments(const std::string& owner);
  Document getDocument(const std::string& owner, const std::string& documentName) const;

  int sz() const;
};

#endif // DOCUMENTMANAGER_H
