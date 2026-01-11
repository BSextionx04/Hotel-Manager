#include <iostream>
#include <string>
#include <sstream>
#include <iomanip>
#include "Hotel.hpp"

using namespace std;

static RoomType parseType(const string& s) {
  if (s=="standard" || s=="Standard") return RoomType::Standard;
  if (s=="deluxe" || s=="Deluxe") return RoomType::Deluxe;
  return RoomType::Suite;
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  Hotel h;
  h.addRoom(RoomType::Standard, 100, Amenity::Wifi | Amenity::Bath);
  h.addRoom(RoomType::Standard, 80,  Amenity::Wifi);
  h.addRoom(RoomType::Deluxe,   160, Amenity::Wifi | Amenity::TV | Amenity::AC);
  h.addRoom(RoomType::Suite,    220, Amenity::Wifi | Amenity::TV | Amenity::AC | Amenity::MiniBar);

  cout << "Hotel Manager — type 'help' for commands.\n";
  string line;
  while (true) {
    cout << "> ";
    if (!getline(cin, line)) break;
    if (line.empty()) continue;
    istringstream iss(line);
    string cmd; iss >> cmd;
    if (cmd=="help") {
      cout << "add-guest <name> <contact>\n"
           << "checkin <guestId> <type: Standard|Deluxe|Suite> <YYYY-MM-DD> <YYYY-MM-DD>\n"
           << "checkout <bookingId>\n"
           << "room <roomId>\n"
           << "guest <guestId>\n"
           << "rev | rev-top\n"
           << "quit\n";
    } else if (cmd=="quit" || cmd=="exit") {
      break;
    } else if (cmd=="add-guest") {
      string name, contact; iss >> quoted(name) >> quoted(contact);
      if (name.empty()) { iss.clear(); iss.str(line.substr(9)); iss >> name >> contact; }
      if (name.empty()) { cout << "usage: add-guest <name> <contact>\n"; continue; }
      int id = h.addGuest(name, contact);
      cout << "guest#" << id << " added\n";
    } else if (cmd=="checkin") {
      string typeS, in, out; int gid; iss >> gid >> typeS >> in >> out;
      if (!iss || in.size()<10 || out.size()<10) { cout << "usage: checkin <guestId> <type> <YYYY-MM-DD> <YYYY-MM-DD>\n"; continue; }
      auto bid = h.checkIn(gid, parseType(typeS), in, out);
      if (!bid) cout << "no available room of that type\n";
      else cout << "booking#" << *bid << " confirmed\n";
    } else if (cmd=="checkout") {
      int bid; iss >> bid;
      if (!iss) { cout << "usage: checkout <bookingId>\n"; continue; }
      cout << (h.checkOut(bid) ? "checked out\n" : "booking not found\n");
    } else if (cmd=="room") {
      int rid; iss >> rid;
      if (!iss) { cout << "usage: room <roomId>\n"; continue; }
      auto r = h.getRoom(rid);
      if (!r) cout << "room not found\n";
      else cout << r->str() << "\n";
    } else if (cmd=="guest") {
      int gid; iss >> gid;
      if (!iss) { cout << "usage: guest <guestId>\n"; continue; }
      auto g = h.getGuest(gid);
      if (!g) cout << "guest not found\n";
      else cout << "guest#" << g->id() << " " << g->name() << " / " << g->contact() << "\n";
    } else if (cmd=="rev") {
      cout << "total revenue (active bookings): $" << h.totalRevenue() << "\n";
    } else if (cmd=="rev-top") {
      auto v = h.bookingsSortedByCostDesc();
      for (auto& b : v) {
        cout << "booking#" << b.id << " guest#" << b.guestId << " room#" << b.roomId
             << " cost=$" << b.totalCost << " [" << b.checkIn << " .. " << b.checkOut << "]\n";
      }
    } else {
      cout << "Unknown. Try 'help'.\n";
    }
  }
  cout << "Bye.\n";
  return 0;
}
