# Hotel Manager (C++)

A command-line hotel management system written in C++. Simulates basic hotel operations such as guest registration, room booking, check-in/check-out, and revenue tracking. The application runs entirely in the terminal and keeps all data in memory for the duration of execution.

---

## Features

- Guest management with auto-incremented guest IDs  
- Room booking by type (Standard, Deluxe, Suite)  
- Automatic selection of the **cheapest available room** by type  
- Check-in and check-out workflow with booking IDs  
- Room and guest lookup by ID  
- Revenue calculation for active bookings  
- Revenue leaderboard sorted by booking cost  

---

## Build & Run Instructions

### macOS / Linux (clang++ / g++)
```bash
cd "/path/to/Hotel Manager"
clang++ -std=c++17 -O2 -Wall -Wextra *.cpp -o hotelmanager
./hotelmanager
```

### Windows (MSYS2 MinGW)
```bash
cd "%USERPROFILE%\Desktop\Hotel Manager"
g++ -std=c++17 -O2 -Wall -Wextra *.cpp -o hotelmanager.exe
./hotelmanager.exe
```

### Windows (MSVC Developer Prompt)
```bat
cd "%USERPROFILE%\Desktop\Hotel Manager"
cl /std:c++17 /EHsc *.cpp /Fe:hotelmanager.exe
hotelmanager.exe
```

---

## Available Commands

```
help
add-guest <name> <contact>
checkin <guestId> <Standard|Deluxe|Suite> <YYYY-MM-DD> <YYYY-MM-DD>
checkout <bookingId>
room <roomId>
guest <guestId>
rev
rev-top
quit
```

> Use quotes for names or contacts containing spaces  
> Example: `add-guest "Sofia Cruz" "sofia@example.com"`

---

## Command Overview

### `add-guest <name> <contact>`
Registers a new guest and assigns an auto-incremented guest ID starting at 1.

**Output:**
```
guest#<id> added
```

---

### `checkin <guestId> <type> <checkIn> <checkOut>`
Books the **cheapest available room** of the requested type for the given date range.

- Room types: `Standard`, `Deluxe`, `Suite` (case-insensitive)
- Booking IDs start at 5000
- Night count uses a simplified 30-day month model
- Minimum stay is 1 night

**Output:**
```
booking#<id> confirmed
```

---

### `checkout <bookingId>`
Checks out a booking, frees the room, and removes the booking from the system.

**Output:**
```
checked out
```

---

### `room <roomId>`
Displays the current status of a room.

**Output format:**
```
[Room#<id> <Type> $<price>/night <Available|Occupied>]
```

---

### `guest <guestId>`
Displays basic guest information.

**Output format:**
```
guest#<id> <name> / <contact>
```

---

### `rev`
Displays the total revenue from all **active** bookings.

---

### `rev-top`
Lists all active bookings sorted by total cost (descending).

**Output format:**
```
booking#<id> guest#<gid> room#<rid> cost=$<total> [<checkIn> .. <checkOut>]
```

---

## Sample Session

```
> add-guest "Sofia" "sofia@example.com"
guest#1 added

> add-guest "Kate" "kate@example.com"
guest#2 added

> checkin 1 Deluxe 2025-09-14 2025-09-16
booking#5000 confirmed

> room 100
[Room#100 Deluxe $160/night Occupied]

> rev
total revenue (active bookings): $320

> rev-top
booking#5000 guest#1 room#100 cost=$320 [2025-09-14 .. 2025-09-16]

> checkout 5000
checked out
```

---
