#include "Room.hpp"
#include <sstream>

Room::Room(int id, RoomType type, int pricePerNight, Amenity amenities)
  : id_(id), type_(type), available_(true), pricePerNight_(pricePerNight), amenities_(amenities) {}

std::string Room::str() const {
  std::ostringstream os;
  os << "[Room#" << id_ << " " << to_string(type_) << " $" << pricePerNight_ << "/night ";
  os << (available_ ? "Available" : "Occupied") << "]";
  return os.str();
}
