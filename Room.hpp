#pragma once
#include <string>
#include "Types.hpp"

class Room {
  int id_;
  RoomType type_;
  bool available_;
  int pricePerNight_;
  Amenity amenities_;
public:
  Room(int id, RoomType type, int pricePerNight, Amenity amenities);

  int id() const { return id_; }
  RoomType type() const { return type_; }
  bool available() const { return available_; }
  int price() const { return pricePerNight_; }
  Amenity amenities() const { return amenities_; }

  void setAvailable(bool a) { available_ = a; }

  std::string str() const;
};
