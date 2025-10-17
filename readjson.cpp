//readjson.cpp

#include <iostream>                                                      // For input/output streams
#include <fstream>                                                       // For file stream handling
#include <nlohmann/json.hpp>                                             // Include nlohmann::json library for JSON parsing

using json = nlohmann::json;                                             // Alias for easier use of json type
using namespace std;                                                     // Use standard namespace

int main() {
    string path = "/home/et/config.json";                                // <-- Path to the JSON configuration file
    ifstream file(path);                                                 // Open the file as input file stream

    if (!file.is_open()) {                                               // Check if file opening failed
        cerr << "Error: Could not open JSON file at " << path << endl;
        return 1;                                                        // Exit program with error code 1
    }

    json config;                                                         // Create a json object
    file >> config;                                                      // Parse JSON file into the json object

    cout << "Unicast IP: " << config["unicast"] << endl; // Print unicast IP

    cout << "\nApplications:" << endl;                                   // Print applications header
    for (auto &app : config["applications"]) {                           // Loop through applications array
        cout << "  Name: " << app["name"]                                // Print application name
             << ", ID: " << app["id"] << endl;                           // Print application ID
    }                    

    cout << "\nServices:" << endl;                                       // Print services header
    for (auto &srv : config["services"]) {                               // Loop through services array
        cout << "  Service ID: " << srv["service"]                       // Print service ID
             << ", Instance: " << srv["instance"]                        // Print instance ID
             << ", Port: " << srv["unreliable"] << endl;                 // Print unreliable port

        for (auto &evt : srv["events"]) {                                // Loop through events inside each service
            cout << "    Event ID: " << evt["event"]                     // Print event ID
                 << ", Update Cycle: " << evt["update-cycle"]            // Print update cycle
                 << " ms" << endl;
        }
    }

    cout << "\nRouting: " << config["routing"] << endl;                  // Print routing type
    cout << "Service Discovery Multicast: "
         << config["service-discovery"]["multicast"] << endl;            // Print multicast address

    return 0;                                                            // End of program
}
