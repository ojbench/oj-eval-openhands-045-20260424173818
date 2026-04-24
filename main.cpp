#include <iostream>
#include <cstdio>
#include <set>
#include <string>

using namespace std;

int main() {
    // Current floor and direction (1 for up, -1 for down)
    int current_floor = 0;
    int direction = 1; // Start going up
    
    // Sets to store requests, using set for automatic sorting
    // up_requests: requests above current floor that need to be served when going up
    // down_requests: requests below current floor that need to be served when going down
    set<int> up_requests;
    set<int> down_requests;
    
    int n;
    cin >> n;
    
    for (int i = 0; i < n; i++) {
        string operation;
        cin >> operation;
        
        if (operation == "add") {
            int floor;
            cin >> floor;
            
            if (floor > current_floor) {
                up_requests.insert(floor);
            } else if (floor < current_floor) {
                down_requests.insert(floor);
            }
            // If floor == current_floor, it's guaranteed not to happen
        }
        else if (operation == "cancel") {
            int floor;
            cin >> floor;
            
            // Remove the request if it exists
            if (floor > current_floor) {
                up_requests.erase(floor);
            } else if (floor < current_floor) {
                down_requests.erase(floor);
            }
        }
        else if (operation == "action") {
            // Rule 1: If no requests, stay in place
            if (up_requests.empty() && down_requests.empty()) {
                // Do nothing, stay at current floor with same direction
                continue;
            }
            
            // Rule 2: If requests in current direction, serve the closest one
            if (direction == 1 && !up_requests.empty()) {
                // Go to the closest floor in the upward direction
                current_floor = *up_requests.begin();
                up_requests.erase(up_requests.begin());
            }
            else if (direction == -1 && !down_requests.empty()) {
                // Go to the closest floor in the downward direction
                current_floor = *down_requests.rbegin();
                down_requests.erase(down_requests.find(current_floor));
            }
            // Rule 3: Otherwise, reverse direction and serve the closest in new direction
            else {
                direction = -direction; // Reverse direction
                
                if (direction == 1 && !up_requests.empty()) {
                    // Now going up, serve the closest upward request
                    current_floor = *up_requests.begin();
                    up_requests.erase(up_requests.begin());
                }
                else if (direction == -1 && !down_requests.empty()) {
                    // Now going down, serve the closest downward request
                    current_floor = *down_requests.rbegin();
                    down_requests.erase(down_requests.find(current_floor));
                }
            }
        }
        else if (operation == "locate") {
            cout << current_floor << endl;
        }
    }
    
    return 0;
}
