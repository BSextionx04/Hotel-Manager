#pragma once
#include <string>

class Guest {
  int id_;
  std::string name_;
  std::string contact_;
public:
  Guest() : id_(0) {}
  Guest(int id, std::string name, std::string contact) : id_(id), name_(std::move(name)), contact_(std::move(contact)) {}
  int id() const { return id_; }
  const std::string& name() const { return name_; }
  const std::string& contact() const { return contact_; }
};
