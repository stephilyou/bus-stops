 /*busstop.cpp*/

//
// A busstop in the Open Street Map.
// 
// Stephi Lyou
// Northwestern University
// CS 211
// 
 
 #include "busstop.h"
 #include "building.h"
 #include "nodes.h"
 #include "dist.h"
 #include "curl_util.h"
 #include "json.hpp"
 #include <string>
 #include <utility>
 #include <stdexcept>

 using json = nlohmann::json;
 using namespace std;


 //
 // constructor
 //
 BusStop::BusStop(int stopID, int busRoute, string stopName, string direction, string location, double lat, double lon)
    :StopID(stopID), BusRoute(busRoute), StopName(stopName), Direction(direction), Location(location), Lat(lat), Lon(lon)
 {

 }

 //
 // print
 //
 // print the information of a bus stop
 void BusStop::print()
 {
   cout << this->StopID << ": bus " << this->BusRoute << ", " << this->StopName << ", " << this->Direction << ", " << this->Location << ", location (" << this->Lat << ", " << this->Lon << ")" << endl;
 }

 //
 // getPredictions
 //
 // get the bus stop predictions
 void BusStop::getPredictions(CURL* curl) 
 {
   string response;
   string api = "8wMsC5PLQTssWUGx7zYGr4Dpx";
   string busRoute = to_string(this->BusRoute);
   string stopID = to_string(this->StopID);

   string url = "http://ctabustracker.com/bustime/api/v2/getpredictions?key=" + api + "&rt=" + busRoute + "&stpid=" + stopID + "&format=json";
   bool found = callWebServer(curl, url, response);

   // reads the information from the url
   // if it is false, bus predictions unavailable
   // else, get the predictions
   if (found == false) {
      cout << "  <<bus predictions unavailable, call failed>>" << endl;
   } else {
      auto jsondata = json::parse(response);
      auto bus_response = jsondata["bustime-response"];
      auto predictions = bus_response["prd"];

      if (predictions.size() == 0)
      {
         cout << "  <<no predictions available>>" << endl;
      }

      // loops through the maps to find the key and value pair we want to print out
      for (auto& M : predictions)
      {
         try {
            cout << "  vehicle #" << stoi(M["vid"].get_ref<std::string&>()) << " on route " << stoi(M["rt"].get_ref<std::string&>()) << " travelling " << M["rtdir"].get_ref<std::string&>() << " to arrive in " << stoi(M["prdctdn"].get_ref<std::string&>()) << " mins" << endl;
         }
         catch (exception& e) {
            cout << "  error" << endl;
            cout << "  malformed CTA response, prediction unavailable" << " (error: " << e.what() << ")" << endl;
         }
      }
   }
 }