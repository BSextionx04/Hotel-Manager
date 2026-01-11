#pragma once
#include <unordered_map>
#include <vector>
#include <set>
#include <optional>
#include "Types.hpp"
#include "Room.hpp"
#include "Guest.hpp"
#include "Booking.hpp"

class Hotel {
  std::unordered_map<int, Room> rooms_;
  std::unordered_map<int, Guest> guests_;
  std::vector<Booking> bookings_;

  struct PriceKey {
    int price; int id;
    bool operator<(const PriceKey& other) const {
      if (price != other.price) return price < other.price;
      return id < other.id;
    }
  };
  std::unordered_map<RoomType, std::set<PriceKey>> available_;

  int nextRoomId_ = 100;
  int nextGuestId_ = 1;
  int nextBookingId_ = 5000;

public:
  int addRoom(RoomType type, int pricePerNight, Amenity amenities);
  int addGuest(const std::string& name, const std::string& contact);

  std::optional<int> findCheapestAvailable(RoomType type) const;
  std::optional<int> checkIn(int guestId, RoomType type, const std::string& in, const std::string& out);
  bool checkOut(int bookingId);

  int totalRevenue() const;
  std::vector<Booking> bookingsSortedByCostDesc() const;

  const Room* getRoom(int roomId) const;
  const Guest* getGuest(int guestId) const;
  const Booking* getBooking(int bookingId) const;

  static int estimateNights(const std::string& in, const std::string& out);
};
