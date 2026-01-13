# Parking Management System - DSA Project

## 🎯 Project Overview
A parking management system using **Stack** and **Queue** data structures with C++ backend and HTML/CSS frontend.

## 🏗️ Architecture
- **Backend (C++)**: All logic, calculations, and data structures
  - Stack for parking lot (LIFO - Last In, First Out)
  - Queue for waiting list (FIFO - First In, First Out)
  - HTTP server for API communication
  
- **Frontend (HTML/CSS)**: UI only
  - Clean, modern interface
  - Real-time updates from C++ backend
  - No business logic in frontend

## 📁 Files
1. **parking_system.cpp** - C++ backend with all logic
2. **parking_ui.html** - HTML/CSS frontend (UI only)
3. **test.html** - Original JavaScript version (reference)

## 🚀 How to Run

### Step 1: Compile C++ Backend
```bash
# Using g++ compiler
g++ parking_system.cpp -o parking_system.exe -lws2_32

# OR using Microsoft Visual C++
cl parking_system.cpp ws2_32.lib
```

### Step 2: Start C++ Server
```bash
parking_system.exe
```

You should see:
```
====================================
 Parking Management System Server
====================================
Server running on http://localhost:8080
Max Parking Spots: 6
Rate: $2.00 per hour
Press Ctrl+C to stop the server
====================================
```

### Step 3: Open UI
Simply open `parking_ui.html` in any web browser:
- Double-click the file, OR
- Right-click → Open with → Chrome/Firefox/Edge

## ✨ Features

### C++ Backend Features:
- ✅ Stack implementation for parking lot (6 spots)
- ✅ Queue implementation for waiting cars
- ✅ Automatic calculations (parking fees, revenue)
- ✅ HTTP server for API communication
- ✅ Real-time data management

### Frontend Features:
- ✅ Modern, responsive UI
- ✅ Visual representation of stack and queue
- ✅ Real-time connection status
- ✅ Receipt generation
- ✅ Live statistics display

## 🎮 How to Use

1. **Park a Car**:
   - Enter license plate (e.g., ABC-123)
   - Click "Park Car" button
   - If parking is full, car goes to waiting queue

2. **Exit a Car**:
   - Click "Exit Car" button
   - Enter hours parked
   - System calculates bill and shows receipt
   - If queue has cars, first waiting car automatically parks

## 💡 DSA Concepts Used

### Stack (Parking Lot):
- **LIFO**: Last car in is first to leave from top
- **Operations**: push() for parking, pop() for exiting
- **Size limit**: Maximum 6 spots

### Queue (Waiting List):
- **FIFO**: First car in queue gets parking spot first
- **Operations**: push() to add to queue, pop() to move to parking
- **Automatic**: Cars move from queue to parking when spots free

## 📊 API Endpoints (C++ Server)

- `GET /status` - Get current parking status
- `POST /park?licensePlate=ABC123` - Park a car
- `POST /exit?hours=2.5` - Exit a car

## 🛠️ Requirements

### For C++ Backend:
- C++ compiler (g++, MinGW, or MSVC)
- Windows OS (uses Winsock2)
- ws2_32 library (for networking)

### For Frontend:
- Any modern web browser
- No additional dependencies

## 📝 Configuration

In `parking_system.cpp`:
- `MAX_PARKING_SPOTS = 6` - Maximum parking capacity
- `RATE_PER_HOUR = 2.0` - Parking rate ($2 per hour)
- Server port: `8080`

## 🔧 Troubleshooting

**Problem**: "C++ Server not running" message
- **Solution**: Make sure you compiled and started `parking_system.exe` first

**Problem**: Compilation errors
- **Solution**: Make sure you link ws2_32 library: `g++ parking_system.cpp -o parking_system.exe -lws2_32`

**Problem**: Port 8080 already in use
- **Solution**: Close other applications using port 8080 or change port in C++ code

## 🎓 Learning Outcomes

1. **Data Structures**: Practical implementation of Stack and Queue
2. **Client-Server Architecture**: Separation of backend logic and frontend UI
3. **HTTP Communication**: Building simple REST API in C++
4. **Real-world Application**: Parking management is a real DSA problem

## 👨‍💻 Author
DSA Project - Stack & Queue Implementation
