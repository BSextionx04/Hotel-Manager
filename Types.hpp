#pragma once
#include <cstdint>
#include <string>

enum class RoomType : uint8_t { Standard=0, Deluxe=1, Suite=2 };

enum class Amenity : uint16_t {
  None   = 0,
  Wifi   = 1 << 0,
  TV     = 1 << 1,
  AC     = 1 << 2,
  MiniBar= 1 << 3,
  Bath   = 1 << 4
};

inline Amenity operator|(Amenity a, Amenity b) {
  return static_cast<Amenity>(static_cast<uint16_t>(a) | static_cast<uint16_t>(b));
}
inline Amenity& operator|=(Amenity& a, Amenity b) {
  a = a | b; return a;
}
inline bool hasAmenity(Amenity set, Amenity flag) {
  return (static_cast<uint16_t>(set) & static_cast<uint16_t>(flag)) != 0;
}

inline std::string to_string(RoomType t) {
  switch (t) {
    case RoomType::Standard: return "Standard";
    case RoomType::Deluxe:   return "Deluxe";
    case RoomType::Suite:    return "Suite";
  }
  return "Unknown";
}
