#include <iostream>
#include <stack>
#include <queue>
#include <string>
#include <sstream>
#include <map>
#include <ctime>
#include <iomanip>
#include <winsock2.h>
#include <ws2tcpip.h>

#pragma comment(lib, "ws2_32.lib")

using namespace std;

// Constants
const int MAX_PARKING_SPOTS = 6;
const double RATE_PER_HOUR = 2.0;

// Data structures
stack<string> parkingStack;
queue<string> waitingQueue;
map<string, time_t> parkingTimes;
double totalRevenue = 0.0;

// Function to get current status as JSON
string getStatus() {
    stringstream ss;
    ss << "{";
    ss << "\"parkedCars\":[";
    
    // Convert stack to array for JSON
    stack<string> tempStack = parkingStack;
    string cars[MAX_PARKING_SPOTS];
    int count = 0;
    while (!tempStack.empty()) {
        cars[count++] = tempStack.top();
        tempStack.pop();
    }
    
    for (int i = 0; i < count; i++) {
        if (i > 0) ss << ",";
        ss << "\"" << cars[count - 1 - i] << "\"";
    }
    ss << "],";
    
    ss << "\"waitingCars\":[";
    queue<string> tempQueue = waitingQueue;
    bool first = true;
    while (!tempQueue.empty()) {
        if (!first) ss << ",";
        ss << "\"" << tempQueue.front() << "\"";
        tempQueue.pop();
        first = false;
    }
    ss << "],";
    
    ss << "\"occupiedSpots\":" << parkingStack.size() << ",";
    ss << "\"maxSpots\":" << MAX_PARKING_SPOTS << ",";
    ss << "\"waitingCount\":" << waitingQueue.size() << ",";
    ss << fixed << setprecision(2);
    ss << "\"totalRevenue\":" << totalRevenue;
    ss << "}";
    
    return ss.str();
}

// Function to park a car
string parkCar(const string& licensePlate) {
    stringstream ss;
    
    if (parkingStack.size() < MAX_PARKING_SPOTS) {
        parkingStack.push(licensePlate);
        parkingTimes[licensePlate] = time(0);
        
        ss << "{\"success\":true,\"message\":\"Car " << licensePlate 
           << " parked successfully in Spot " << parkingStack.size() << "!\",";
        ss << "\"status\":" << getStatus() << "}";
    } else {
        waitingQueue.push(licensePlate);
        
        ss << "{\"success\":true,\"message\":\"Parking full! Car " << licensePlate 
           << " added to waiting queue (Position " << waitingQueue.size() << ")\",";
        ss << "\"status\":" << getStatus() << "}";
    }
    
    return ss.str();
}

// Function to exit a car
string exitCar(double hours) {
    stringstream ss;
    
    if (parkingStack.empty()) {
        ss << "{\"success\":false,\"message\":\"No cars in parking lot!\"}";
        return ss.str();
    }
    
    if (hours <= 0) {
        ss << "{\"success\":false,\"message\":\"Invalid hours!\"}";
        return ss.str();
    }
    
    string exitingCar = parkingStack.top();
    parkingStack.pop();
    parkingTimes.erase(exitingCar);
    
    double bill = hours * RATE_PER_HOUR;
    totalRevenue += bill;
    
    string nextCarMessage = "";
    if (!waitingQueue.empty()) {
        string nextCar = waitingQueue.front();
        waitingQueue.pop();
        parkingStack.push(nextCar);
        parkingTimes[nextCar] = time(0);
        nextCarMessage = " Car " + nextCar + " moved from queue to parking.";
    }
    
    ss << "{\"success\":true,";
    ss << "\"exitedCar\":\"" << exitingCar << "\",";
    ss << fixed << setprecision(2);
    ss << "\"hours\":" << hours << ",";
    ss << "\"bill\":" << bill << ",";
    ss << "\"message\":\"Car " << exitingCar << " exited." << nextCarMessage << "\",";
    ss << "\"status\":" << getStatus() << "}";
    
    return ss.str();
}

// URL decode function
string urlDecode(const string& str) {
    string result;
    for (size_t i = 0; i < str.length(); i++) {
        if (str[i] == '+') {
            result += ' ';
        } else if (str[i] == '%' && i + 2 < str.length()) {
            int value;
            sscanf(str.substr(i + 1, 2).c_str(), "%x", &value);
            result += static_cast<char>(value);
            i += 2;
        } else {
            result += str[i];
        }
    }
    return result;
}

// Parse POST data
map<string, string> parsePostData(const string& data) {
    map<string, string> params;
    stringstream ss(data);
    string pair;
    
    while (getline(ss, pair, '&')) {
        size_t pos = pair.find('=');
        if (pos != string::npos) {
            string key = urlDecode(pair.substr(0, pos));
            string value = urlDecode(pair.substr(pos + 1));
            params[key] = value;
        }
    }
    
    return params;
}

// HTTP Server
void runServer() {
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        cerr << "WSAStartup failed" << endl;
        return;
    }
    
    SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (serverSocket == INVALID_SOCKET) {
        cerr << "Socket creation failed" << endl;
        WSACleanup();
        return;
    }
    
    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port = htons(8080);
    
    if (bind(serverSocket, (sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
        cerr << "Bind failed" << endl;
        closesocket(serverSocket);
        WSACleanup();
        return;
    }
    
    if (listen(serverSocket, 5) == SOCKET_ERROR) {
        cerr << "Listen failed" << endl;
        closesocket(serverSocket);
        WSACleanup();
        return;
    }
    
    cout << "====================================" << endl;
    cout << " Parking Management System Server" << endl;
    cout << "====================================" << endl;
    cout << "Server running on http://localhost:8080" << endl;
    cout << "Max Parking Spots: " << MAX_PARKING_SPOTS << endl;
    cout << "Rate: $" << RATE_PER_HOUR << " per hour" << endl;
    cout << "Press Ctrl+C to stop the server" << endl;
    cout << "====================================" << endl << endl;
    
    while (true) {
        SOCKET clientSocket = accept(serverSocket, NULL, NULL);
        if (clientSocket == INVALID_SOCKET) {
            continue;
        }
        
        char buffer[4096] = {0};
        int bytesReceived = recv(clientSocket, buffer, sizeof(buffer), 0);
        
        if (bytesReceived > 0) {
            string request(buffer);
            string response;
            string contentType = "application/json";
            
            // Parse request
            if (request.find("GET /status") == 0) {
                response = getStatus();
            } else if (request.find("POST /park") == 0) {
                size_t bodyPos = request.find("\r\n\r\n");
                if (bodyPos != string::npos) {
                    string body = request.substr(bodyPos + 4);
                    map<string, string> params = parsePostData(body);
                    response = parkCar(params["licensePlate"]);
                }
            } else if (request.find("POST /exit") == 0) {
                size_t bodyPos = request.find("\r\n\r\n");
                if (bodyPos != string::npos) {
                    string body = request.substr(bodyPos + 4);
                    map<string, string> params = parsePostData(body);
                    double hours = atof(params["hours"].c_str());
                    response = exitCar(hours);
                }
            } else {
                response = "{\"error\":\"Invalid endpoint\"}";
            }
            
            // Build HTTP response
            stringstream httpResponse;
            httpResponse << "HTTP/1.1 200 OK\r\n";
            httpResponse << "Content-Type: " << contentType << "\r\n";
            httpResponse << "Access-Control-Allow-Origin: *\r\n";
            httpResponse << "Access-Control-Allow-Methods: GET, POST\r\n";
            httpResponse << "Access-Control-Allow-Headers: Content-Type\r\n";
            httpResponse << "Content-Length: " << response.length() << "\r\n";
            httpResponse << "\r\n";
            httpResponse << response;
            
            string httpResp = httpResponse.str();
            send(clientSocket, httpResp.c_str(), httpResp.length(), 0);
            
            // Log the request
            if (request.find("POST /park") == 0) {
                cout << "[PARK] New car parked. Occupied: " << parkingStack.size() 
                     << "/" << MAX_PARKING_SPOTS << endl;
            } else if (request.find("POST /exit") == 0) {
                cout << "[EXIT] Car exited. Revenue: $" << fixed << setprecision(2) 
                     << totalRevenue << endl;
            }
        }
        
        closesocket(clientSocket);
    }
    
    closesocket(serverSocket);
    WSACleanup();
}

int main() {
    runServer();
    return 0;
}
