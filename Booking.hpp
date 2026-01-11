#pragma once
#include <string>

struct Booking {
  int id;
  int guestId;
  int roomId;
  std::string checkIn;
  std::string checkOut;
  int totalCost;
};
