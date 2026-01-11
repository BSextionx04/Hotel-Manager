#include "Hotel.hpp"
#include <algorithm>

static int toInt(const std::string& s, size_t pos, size_t len) {
  int v = 0;
  for (size_t i=0;i<len && pos+i<s.size();++i) v = v*10 + (s[pos+i]-'0');
  return v;
}

int Hotel::estimateNights(const std::string& in, const std::string& out) {
  if (in.size()<10 || out.size()<10) return 1;
  int y1=toInt(in,0,4), m1=toInt(in,5,2), d1=toInt(in,8,2);
  int y2=toInt(out,0,4), m2=toInt(out,5,2), d2=toInt(out,8,2);
  int days1 = y1*360 + m1*30 + d1;
  int days2 = y2*360 + m2*30 + d2;
  int diff = days2 - days1;
  return diff > 0 ? diff : 1;
}

int Hotel::addRoom(RoomType type, int pricePerNight, Amenity amenities) {
  int id = nextRoomId_++;
  rooms_.emplace(id, Room{id, type, pricePerNight, amenities});
  available_[type].insert(PriceKey{pricePerNight, id});
  return id;
}

int Hotel::addGuest(const std::string& name, const std::string& contact) {
  int id = nextGuestId_++;
  guests_.emplace(id, Guest{id, name, contact});
  return id;
}

std::optional<int> Hotel::findCheapestAvailable(RoomType type) const {
  auto it = available_.find(type);
  if (it == available_.end() || it->second.empty()) return std::nullopt;
  return it->second.begin()->id;
}

std::optional<int> Hotel::checkIn(int guestId, RoomType type, const std::string& in, const std::string& out) {
  auto rid = findCheapestAvailable(type);
  if (!rid) return std::nullopt;
  int roomId = *rid;
  auto rIt = rooms_.find(roomId);
  if (rIt == rooms_.end()) return std::nullopt;
  Room& room = rIt->second;
  room.setAvailable(false);
  auto& setRef = available_[type];
  setRef.erase(PriceKey{room.price(), roomId});

  int nights = estimateNights(in, out);
  int cost = nights * room.price();

  int bid = nextBookingId_++;
  bookings_.push_back(Booking{bid, guestId, roomId, in, out, cost});
  return bid;
}

bool Hotel::checkOut(int bookingId) {
  auto it = std::find_if(bookings_.begin(), bookings_.end(), [&](const Booking& b){ return b.id == bookingId; });
  if (it == bookings_.end()) return false;
  auto rIt = rooms_.find(it->roomId);
  if (rIt != rooms_.end()) {
    Room& room = rIt->second;
    room.setAvailable(true);
    available_[room.type()].insert(PriceKey{room.price(), room.id()});
  }
  *it = bookings_.back();
  bookings_.pop_back();
  return true;
}

int Hotel::totalRevenue() const {
  int total = 0;
  for (const auto& b : bookings_) total += b.totalCost;
  return total;
}

std::vector<Booking> Hotel::bookingsSortedByCostDesc() const {
  auto v = bookings_;
  std::sort(v.begin(), v.end(), [](const Booking& a, const Booking& b){
    if (a.totalCost != b.totalCost) return a.totalCost > b.totalCost;
    return a.id < b.id;
  });
  return v;
}

const Room* Hotel::getRoom(int roomId) const {
  auto it = rooms_.find(roomId);
  return it==rooms_.end() ? nullptr : &it->second;
}

const Guest* Hotel::getGuest(int guestId) const {
  auto it = guests_.find(guestId);
  return it==guests_.end() ? nullptr : &it->second;
}

const Booking* Hotel::getBooking(int bookingId) const {
  auto it = std::find_if(bookings_.begin(), bookings_.end(), [&](const Booking& b){ return b.id == bookingId; });
  return it==bookings_.end() ? nullptr : &(*it);
}
